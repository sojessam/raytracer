#include "io/scene_loader.hpp"
#include "geometry/plane.hpp"
#include "geometry/sphere.hpp"
#include "io/obj_loader.hpp"
#include "io/read_file.hpp"
#include "material/lambert_shader.hpp"
#include "material/mirror.hpp"

#include <nlohmann/json.hpp>

#include <algorithm>
#include <cmath>
#include <cstddef>
#include <fstream>
#include <initializer_list>
#include <limits>
#include <memory>
#include <regex>
#include <set>
#include <sstream>
#include <stdexcept>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

namespace raytracer {
namespace {

using Json = nlohmann::json;

std::string memberPath(const std::string &path, const std::string &key) {
  return path.empty() ? key : path + "." + key;
}

// A field the reader doesn't know is refused, except in a file with a newer
// minor version: there it is ignored with a warning (RFC 01).
struct UnknownFields {
  bool ignored;
  std::vector<std::string> &warnings;

  void check(const Json &object, const std::string &path,
             std::initializer_list<std::string_view> known) const {
    if (!object.is_object()) {
      return;
    }
    for (const auto &item : object.items()) {
      if (std::find(known.begin(), known.end(), item.key()) != known.end()) {
        continue;
      }
      const std::string message = memberPath(path, item.key()) + " is not a known field";
      if (!ignored) {
        throw std::runtime_error(message);
      }
      warnings.push_back(message + ": ignored");
    }
  }
};

const Json &field(const Json &object, const std::string &path,
                  const std::string &key) {
  if (!object.is_object() || !object.contains(key)) {
    throw std::runtime_error(memberPath(path, key) + " is required");
  }
  return object.at(key);
}

double number(const Json &object, const std::string &path, const std::string &key) {
  const Json &value = field(object, path, key);
  if (!value.is_number() || !std::isfinite(value.get<double>())) {
    throw std::runtime_error(memberPath(path, key) + " must be a finite number");
  }
  return value.get<double>();
}

// Builds a domain object, reporting the JSON field when it rejects a value.
template <typename Make>
auto build(const std::string &path, Make make) -> decltype(make()) {
  try {
    return make();
  } catch (const std::invalid_argument &error) {
    throw std::runtime_error(path + ": " + error.what());
  }
}

// Every number is a double: an integer field holds a whole number, like 5 or 5.0.
int integer(const Json &object, const std::string &path, const std::string &key) {
  const double value = number(object, path, key);
  if (value != std::floor(value) || value < std::numeric_limits<int>::min() ||
      value > std::numeric_limits<int>::max()) {
    throw std::runtime_error(memberPath(path, key) +
                             " must be a whole number within the supported range");
  }
  return static_cast<int>(value);
}

unsigned int dimension(const Json &object, const std::string &path,
                       const std::string &key) {
  const int value = integer(object, path, key);
  if (value < 1) {
    throw std::runtime_error(memberPath(path, key) + " must be at least 1");
  }
  return static_cast<unsigned int>(value);
}

// Colour components are checked here: Colour itself allows values above 1,
// which appear while shading.
double component(const Json &object, const std::string &path,
                 const std::string &key) {
  const double value = number(object, path, key);
  if (value < 0.0 || value > 1.0) {
    throw std::runtime_error(memberPath(path, key) + " must be in [0, 1]");
  }
  return value;
}

std::string string(const Json &object, const std::string &path,
                   const std::string &key) {
  const Json &value = field(object, path, key);
  if (!value.is_string() || value.get_ref<const std::string &>().empty()) {
    throw std::runtime_error(memberPath(path, key) + " must be a non-empty string");
  }
  return value.get<std::string>();
}

Vector vector(const Json &object, const std::string &path, const std::string &key,
              const UnknownFields &unknown) {
  const Json &value = field(object, path, key);
  const std::string child = memberPath(path, key);
  unknown.check(value, child, {"x", "y", "z"});
  return Vector(number(value, child, "x"), number(value, child, "y"),
                number(value, child, "z"));
}

Colour colour(const Json &object, const std::string &path, const std::string &key,
              const UnknownFields &unknown) {
  const Json &value = field(object, path, key);
  const std::string child = memberPath(path, key);
  unknown.check(value, child, {"r", "g", "b"});
  return Colour(component(value, child, "r"), component(value, child, "g"),
                component(value, child, "b"));
}

// Parses the JSON and refuses a field that appears twice in the same object:
// nlohmann/json would silently keep the last copy.
Json parse(std::istream &input) {
  std::vector<std::set<std::string>> keys;
  const auto refuseRepeats = [&keys](int, Json::parse_event_t event, Json &parsed) {
    if (event == Json::parse_event_t::object_start) {
      keys.emplace_back();
    } else if (event == Json::parse_event_t::object_end) {
      keys.pop_back();
    } else if (event == Json::parse_event_t::key &&
               !keys.back().insert(parsed.get<std::string>()).second) {
      throw std::runtime_error("field " + parsed.get<std::string>() +
                               " appears twice in the same object");
    }
    return true;
  };
  try {
    return Json::parse(input, refuseRepeats);
  } catch (const Json::exception &error) {
    throw std::runtime_error(std::string("Invalid scene JSON: ") + error.what());
  }
}

// Returns whether the file follows a newer minor version than "1.0".
// A file without a version follows "1.0".
bool newerMinorVersion(const Json &document) {
  if (!document.contains("version")) {
    return false;
  }
  const std::string version = string(document, "", "version");
  std::smatch parts;
  if (!std::regex_match(version, parts, std::regex(R"((0|[1-9]\d*)\.(0|[1-9]\d*))"))) {
    throw std::runtime_error("version must be \"MAJOR.MINOR\", not " + version);
  }
  if (parts[1] != "1") {
    throw std::runtime_error("version " + version +
                             " is not supported: this reader knows version 1.0");
  }
  return parts[2] != "0";
}

// A model path is relative and stays in the scene's folder or below it.
std::string modelPath(const Json &object, const std::string &path) {
  const std::string obj = string(object, path, "obj");
  const std::filesystem::path relative(obj);
  if (relative.has_root_path() || (obj.size() > 1 && obj[1] == ':')) {
    throw std::runtime_error(path + ".obj must be a relative path: " + obj);
  }
  for (const auto &part : relative) {
    if (part == "..") {
      throw std::runtime_error(path + ".obj must not leave the scene's folder: " + obj);
    }
  }
  return obj;
}

void addObject(Scene &scene, const Json &object, const std::string &path,
               const SceneLoader::ModelReader &models,
               const UnknownFields &unknown) {
  const std::string type = string(object, path, "type");
  if (type == "sphere") {
    unknown.check(object, path, {"type", "name", "position", "material", "radius"});
  } else if (type == "plane") {
    unknown.check(object, path, {"type", "name", "position", "material", "normal"});
  } else if (type == "mesh") {
    unknown.check(object, path, {"type", "name", "position", "material", "obj"});
  } else {
    throw std::runtime_error(path + ".type is unsupported: " + type);
  }
  if (object.contains("name") && !object.at("name").is_string()) {
    throw std::runtime_error(path + ".name must be a string");
  }

  const Vector position = vector(object, path, "position", unknown);
  const Json &material = field(object, path, "material");
  const std::string materialPath = path + ".material";
  unknown.check(material, materialPath, {"colour", "reflectivity"});
  std::shared_ptr<Material> shader = std::make_shared<LambertShader>(
      colour(material, materialPath, "colour", unknown));
  const double reflectivity = number(material, materialPath, "reflectivity");
  if (reflectivity != 0.0) {
    shader = build(materialPath, [&] {
      return std::make_shared<Mirror>(reflectivity, shader);
    });
  }

  if (type == "sphere") {
    const double radius = number(object, path, "radius");
    scene.add(build(path, [&] {
      return std::make_unique<Sphere>(position, radius, shader);
    }));
    return;
  }

  if (type == "mesh") {
    const std::string obj = modelPath(object, path);
    try {
      std::istringstream model(models(obj));
      auto mesh = std::make_unique<Mesh>(ObjLoader().read(model, shader));
      mesh->translate(position);
      scene.add(std::move(mesh));
    } catch (const std::runtime_error &error) {
      throw std::runtime_error(path + ".obj: " + error.what());
    }
    return;
  }

  const Vector normal = vector(object, path, "normal", unknown);
  scene.add(build(path, [&] {
    return std::make_unique<Plane>(position, normal, shader);
  }));
}

} // namespace

SceneFile SceneLoader::load(const std::filesystem::path &filepath) const {
  std::ifstream input(filepath);
  if (!input) {
    throw std::runtime_error("Cannot open scene file: " + filepath.string());
  }
  try {
    return read(input, filepath.parent_path());
  } catch (const std::runtime_error &error) {
    throw std::runtime_error(filepath.string() + ": " + error.what());
  }
}

SceneFile SceneLoader::read(std::istream &input,
                            const std::filesystem::path &sceneDirectory) const {
  return read(input, [&sceneDirectory](const std::string &obj) {
    return readFile(sceneDirectory / obj);
  });
}

SceneFile SceneLoader::read(std::istream &input, const ModelReader &models) const {
  const Json document = parse(input);
  if (!document.is_object()) {
    throw std::runtime_error("the scene must be a JSON object");
  }
  std::vector<std::string> warnings;
  const UnknownFields unknown{newerMinorVersion(document), warnings};
  unknown.check(document, "", {"version", "image", "camera", "reflections",
                               "ambient", "background", "sun", "objects"});

  const Json &image = field(document, "", "image");
  unknown.check(image, "image", {"width", "height"});
  const unsigned int width = dimension(image, "image", "width");
  const unsigned int height = dimension(image, "image", "height");
  if (width > std::numeric_limits<unsigned int>::max() / height) {
    throw std::runtime_error("image dimensions exceed the supported pixel count");
  }

  const Json &camera = field(document, "", "camera");
  unknown.check(camera, "camera", {"eye", "screenCentre", "screenWidth"});
  const Vector eye = vector(camera, "camera", "eye", unknown);
  const Vector screenCentre = vector(camera, "camera", "screenCentre", unknown);
  const double screenWidth = number(camera, "camera", "screenWidth");
  const Json &sun = field(document, "", "sun");
  unknown.check(sun, "sun", {"direction"});
  const Vector sunlight = vector(sun, "sun", "direction", unknown);
  const double ambient = number(document, "", "ambient");
  const int reflections = integer(document, "", "reflections");
  const Colour background = colour(document, "", "background", unknown);

  SceneFile sceneFile{
      build("sun.direction, ambient",
            [&] { return Scene(sunlight * -1.0, ambient); }),
      build("camera", [&] { return Camera(eye, screenCentre, screenWidth); }),
      width, height,
      build("reflections", [&] { return RayTracer(background, reflections); }),
      {}};

  const Json &objects = field(document, "", "objects");
  if (!objects.is_array()) {
    throw std::runtime_error("objects must be an array");
  }
  for (std::size_t index = 0; index < objects.size(); ++index) {
    addObject(sceneFile.scene, objects[index],
              "objects[" + std::to_string(index) + "]", models, unknown);
  }
  sceneFile.warnings = std::move(warnings);
  return sceneFile;
}

} // namespace raytracer
