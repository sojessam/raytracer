#include "io/scene_loader.hpp"
#include "geometry/plane.hpp"
#include "geometry/sphere.hpp"
#include "io/obj_loader.hpp"
#include "material/lambert_shader.hpp"

#include <nlohmann/json.hpp>

#include <cmath>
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

double fraction(const Json &object, const std::string &path, const std::string &key) {
  const double value = number(object, path, key);
  if (value < 0.0 || value > 1.0) {
    throw std::runtime_error(memberPath(path, key) + " must be in [0, 1]");
  }
  return value;
}

double positive(const Json &object, const std::string &path, const std::string &key) {
  const double value = number(object, path, key);
  if (value <= 0.0) {
    throw std::runtime_error(memberPath(path, key) + " must be positive");
  }
  return value;
}

int integer(const Json &object, const std::string &path, const std::string &key,
            int minimum) {
  const Json &fieldValue = field(object, path, key);
  const double value = number(object, path, key);
  if (!fieldValue.is_number_integer() || value < minimum ||
      value > std::numeric_limits<int>::max()) {
    throw std::runtime_error(memberPath(path, key) +
                             " must be an integer of at least " +
                             std::to_string(minimum) + " within the supported range");
  }
  return static_cast<int>(value);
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

void requireDirection(const Vector &direction, const std::string &path) {
  const double length = direction.length();
  if (!std::isfinite(length) || length <= 0.0) {
    throw std::runtime_error(path + " must have a finite, non-zero length");
  }
}

Colour colour(const Json &object, const std::string &path, const std::string &key) {
  const Json &value = field(object, path, key);
  const std::string child = memberPath(path, key);
  return Colour(fraction(value, child, "r"), fraction(value, child, "g"),
                fraction(value, child, "b"));
}

void addObject(SceneFile &sceneFile, const Json &object, const std::string &path,
               const std::filesystem::path &assetDirectory) {
  const std::string type = string(object, path, "type");
  if (type != "sphere" && type != "plane" && type != "mesh") {
    throw std::runtime_error(path + ".type is unsupported: " + type);
  }

  const Vector position = vector(object, path, "position");
  const Json &material = field(object, path, "material");
  const std::string materialPath = path + ".material";
  auto shader = std::make_shared<LambertShader>(
      colour(material, materialPath, "colour"),
      fraction(material, materialPath, "reflectivity"));

  if (type == "sphere") {
    sceneFile.scene.add(std::make_unique<Sphere>(
        position, positive(object, path, "radius"), shader));
  } else if (type == "plane") {
    const Vector normal = vector(object, path, "normal");
    requireDirection(normal, path + ".normal");
    sceneFile.scene.add(std::make_unique<Plane>(position, normal, shader));
  } else {
    const std::filesystem::path model = string(object, path, "obj");
    try {
      auto mesh = ObjLoader().load((assetDirectory / model).string(), shader, position);
      sceneFile.triangleCount += mesh.size();
      sceneFile.scene.add(std::make_unique<Mesh>(std::move(mesh)));
    } catch (const std::runtime_error &error) {
      throw std::runtime_error(path + ".obj: " + error.what());
    } catch (const std::logic_error &error) {
      throw std::runtime_error(path + ".obj: " + error.what());
    }
  }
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
                            const std::filesystem::path &assetDirectory) const {
  Json document;
  try {
    document = Json::parse(input);
  } catch (const Json::exception &error) {
    throw std::runtime_error(std::string("Invalid scene JSON: ") + error.what());
  }

  const Json &image = field(document, "", "image");
  const auto width = static_cast<unsigned int>(integer(image, "image", "width", 1));
  const auto height = static_cast<unsigned int>(integer(image, "image", "height", 1));
  if (width > std::numeric_limits<unsigned int>::max() / height) {
    throw std::runtime_error("image dimensions exceed the supported pixel count");
  }

  const Json &camera = field(document, "", "camera");
  const Vector eye = vector(camera, "camera", "eye");
  const Vector screenCentre = vector(camera, "camera", "screenCentre");
  requireDirection(screenCentre - eye, "camera.screenCentre relative to eye");
  const double screenWidth = positive(camera, "camera", "screenWidth");
  const Vector sunlight = vector(field(document, "", "sun"), "sun", "direction");
  requireDirection(sunlight, "sun.direction");

  SceneFile sceneFile{
      Scene(sunlight * -1.0, fraction(document, "", "ambient")),
      Camera(eye, screenCentre, screenWidth), width, height,
      integer(document, "", "reflections", 0), colour(document, "", "background"), 0};

  const Json &objects = field(document, "", "objects");
  if (!objects.is_array()) {
    throw std::runtime_error("objects must be an array");
  }
  for (std::size_t index = 0; index < objects.size(); ++index) {
    addObject(sceneFile, objects[index], "objects[" + std::to_string(index) + "]",
              assetDirectory);
  }
  return sceneFile;
}

} // namespace raytracer
