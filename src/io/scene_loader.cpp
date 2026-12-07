#include "io/scene_loader.hpp"
#include "geometry/plane.hpp"
#include "geometry/sphere.hpp"
#include "io/obj_loader.hpp"
#include "material/lambert_shader.hpp"
#include "material/mirror.hpp"

#include <nlohmann/json.hpp>

#include <cmath>
#include <cstddef>
#include <fstream>
#include <limits>
#include <memory>
#include <stdexcept>
#include <string>
#include <utility>

namespace raytracer {
namespace {

using Json = nlohmann::json;

std::string memberPath(const std::string &path, const std::string &key) {
  return path.empty() ? key : path + "." + key;
}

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

int integer(const Json &object, const std::string &path, const std::string &key) {
  const double value = number(object, path, key);
  if (!field(object, path, key).is_number_integer() ||
      value < std::numeric_limits<int>::min() ||
      value > std::numeric_limits<int>::max()) {
    throw std::runtime_error(memberPath(path, key) +
                             " must be an integer within the supported range");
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

Vector vector(const Json &object, const std::string &path, const std::string &key) {
  const Json &value = field(object, path, key);
  const std::string child = memberPath(path, key);
  return Vector(number(value, child, "x"), number(value, child, "y"),
                number(value, child, "z"));
}

Colour colour(const Json &object, const std::string &path, const std::string &key) {
  const Json &value = field(object, path, key);
  const std::string child = memberPath(path, key);
  return Colour(component(value, child, "r"), component(value, child, "g"),
                component(value, child, "b"));
}

void addObject(Scene &scene, const Json &object, const std::string &path,
               const std::filesystem::path &sceneDirectory) {
  const std::string type = string(object, path, "type");
  if (type != "sphere" && type != "plane" && type != "mesh") {
    throw std::runtime_error(path + ".type is unsupported: " + type);
  }

  const Vector position = vector(object, path, "position");
  const Json &material = field(object, path, "material");
  const std::string materialPath = path + ".material";
  std::shared_ptr<Material> shader =
      std::make_shared<LambertShader>(colour(material, materialPath, "colour"));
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
    const auto objPath = sceneDirectory / string(object, path, "obj");
    try {
      auto mesh = std::make_unique<Mesh>(ObjLoader().load(objPath.string(), shader));
      mesh->translate(position);
      scene.add(std::move(mesh));
    } catch (const std::runtime_error &error) {
      throw std::runtime_error(path + ".obj: " + error.what());
    }
    return;
  }

  const Vector normal = vector(object, path, "normal");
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
  Json document;
  try {
    document = Json::parse(input);
  } catch (const Json::exception &error) {
    throw std::runtime_error(std::string("Invalid scene JSON: ") + error.what());
  }

  const Json &image = field(document, "", "image");
  const unsigned int width = dimension(image, "image", "width");
  const unsigned int height = dimension(image, "image", "height");
  if (width > std::numeric_limits<unsigned int>::max() / height) {
    throw std::runtime_error("image dimensions exceed the supported pixel count");
  }

  const Json &camera = field(document, "", "camera");
  const Vector eye = vector(camera, "camera", "eye");
  const Vector screenCentre = vector(camera, "camera", "screenCentre");
  const double screenWidth = number(camera, "camera", "screenWidth");
  const Vector sunlight = vector(field(document, "", "sun"), "sun", "direction");
  const double ambient = number(document, "", "ambient");
  const int reflections = integer(document, "", "reflections");
  const Colour background = colour(document, "", "background");

  SceneFile sceneFile{
      build("sun.direction, ambient",
            [&] { return Scene(sunlight * -1.0, ambient); }),
      build("camera", [&] { return Camera(eye, screenCentre, screenWidth); }),
      width, height,
      build("reflections", [&] { return RayTracer(background, reflections); })};

  const Json &objects = field(document, "", "objects");
  if (!objects.is_array()) {
    throw std::runtime_error("objects must be an array");
  }
  for (std::size_t index = 0; index < objects.size(); ++index) {
    addObject(sceneFile.scene, objects[index],
              "objects[" + std::to_string(index) + "]", sceneDirectory);
  }
  return sceneFile;
}

} // namespace raytracer
