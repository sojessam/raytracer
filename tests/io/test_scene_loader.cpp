#include "io/scene_loader.hpp"
#include "material/material.hpp"
#include "math/ray.hpp"

#include <catch2/catch_test_macros.hpp>
#include <catch2/matchers/catch_matchers_floating_point.hpp>
#include <catch2/matchers/catch_matchers_string.hpp>
#include <cmath>
#include <filesystem>
#include <sstream>
#include <string>

namespace {

const std::string sceneJson = R"({
  "image": {"width": 64, "height": 32},
  "camera": {
    "eye": {"x": 1, "y": 2, "z": 3},
    "screenCentre": {"x": 2, "y": 2, "z": 3},
    "screenWidth": 2
  },
  "reflections": 4,
  "ambient": 0.1,
  "background": {"r": 0.4, "g": 0.6, "b": 0.8},
  "sun": {"direction": {"x": 1, "y": -2, "z": 0}},
  "objects": [
    {"type": "sphere", "position": {"x": 5, "y": 2, "z": 3}, "radius": 1,
     "material": {"colour": {"r": 0.8, "g": 0.4, "b": 0.2}, "reflectivity": 0.6}}
  ]
})";

} // namespace

TEST_CASE("SceneLoader reads the scene, camera and render settings", "[scene_loader]") {
  using Catch::Matchers::WithinAbs;
  std::istringstream input(sceneJson);

  auto file = raytracer::SceneLoader().read(input);

  REQUIRE(file.width == 64);
  REQUIRE(file.height == 32);
  REQUIRE(file.reflections == 4);
  REQUIRE(file.background.b() == 0.8);
  REQUIRE(file.scene.ambient() == 0.1);
  REQUIRE_THAT(file.scene.toLight().x(), WithinAbs(-1.0 / std::sqrt(5.0), 1e-9));
  REQUIRE(file.camera.direction().x() == 1.0);
  auto hit = file.scene.nearestHit(file.camera.rayThroughCenter());
  REQUIRE(hit.has_value());
  REQUIRE(hit->point.x() == 4.0);
  REQUIRE(hit->material->reflectivity() == 0.6);
  REQUIRE(hit->material->shade().r() == 0.8);
}

TEST_CASE("SceneLoader identifies unreadable or invalid scene input", "[scene_loader]") {
  using Catch::Matchers::ContainsSubstring;

  SECTION("malformed JSON") {
    std::istringstream input("{");
    REQUIRE_THROWS_WITH(raytracer::SceneLoader().read(input),
                        ContainsSubstring("JSON"));
  }
  SECTION("invalid dimensions") {
    std::string invalid = sceneJson;
    invalid.replace(invalid.find("64"), 2, "0");
    std::istringstream input(invalid);
    REQUIRE_THROWS_WITH(raytracer::SceneLoader().read(input),
                        ContainsSubstring("image.width"));
  }
  SECTION("unknown shape") {
    std::string invalid = sceneJson;
    invalid.replace(invalid.find("sphere"), 6, "capsule");
    std::istringstream input(invalid);
    REQUIRE_THROWS_WITH(raytracer::SceneLoader().read(input),
                        ContainsSubstring("objects[0].type"));
  }
}

TEST_CASE("SceneLoader resolves and places a mesh relative to the scene file",
          "[scene_loader]") {
  using raytracer::Ray;
  using raytracer::Vector;
  const auto assets = std::filesystem::path(__FILE__).parent_path() /
                      "../../assets";
  std::string mesh = sceneJson;
  const auto sphereStart = mesh.find("{\"type\": \"sphere\"");
  const auto materialStart = mesh.find("\"material\"", sphereStart);
  mesh.replace(sphereStart, materialStart - sphereStart,
               R"({"type": "mesh", "obj": "models/pyramid.obj",
                   "position": {"x": 2, "y": 0, "z": 4}, )");
  std::istringstream input(mesh);

  auto file = raytracer::SceneLoader().read(input, assets);

  const auto hit = file.scene.nearestHit(Ray(Vector(3.7, 0, 0), Vector(0, 0, 1)));
  REQUIRE(hit.has_value());
  REQUIRE(hit->point.z() > 5.0);
  REQUIRE(hit->material->reflectivity() == 0.6);
  REQUIRE(file.triangleCount == 6);
}
