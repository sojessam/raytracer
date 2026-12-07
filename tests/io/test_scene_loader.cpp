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
     "material": {"colour": {"r": 0.8, "g": 0.4, "b": 0.2}, "reflectivity": 0.6}},
    {"type": "plane", "position": {"x": 0, "y": 0, "z": 0},
     "normal": {"x": 0, "y": 1, "z": 0},
     "material": {"colour": {"r": 0.5, "g": 0.5, "b": 0.5}, "reflectivity": 0}}
  ]
})";

} // namespace

TEST_CASE("SceneLoader reads the scene, camera and render settings", "[scene_loader]") {
  using Catch::Matchers::WithinAbs;
  std::istringstream input(sceneJson);

  auto file = raytracer::SceneLoader().read(input);

  REQUIRE(file.width == 64);
  REQUIRE(file.height == 32);
  REQUIRE(file.tracer.reflections() == 4);
  REQUIRE(file.tracer.background().b() == 0.8);
  REQUIRE(file.scene.ambient() == 0.1);
  REQUIRE_THAT(file.scene.toLight().x(), WithinAbs(-1.0 / std::sqrt(5.0), 1e-9));
  REQUIRE(file.camera.direction().x() == 1.0);
  auto hit = file.scene.nearestHit(file.camera.rayThroughCenter());
  REQUIRE(hit.has_value());
  REQUIRE(hit->point.x() == 4.0);
  REQUIRE(hit->material->reflectivity() == 0.6);
  REQUIRE(hit->material->shade().r() == 0.8);

  const raytracer::Ray down(file.camera.position(), raytracer::Vector(0, -1, 0));
  const auto floor = file.scene.nearestHit(down);
  REQUIRE(floor.has_value());
  REQUIRE(floor->point.y() == 0.0);
  REQUIRE(floor->material->shade().r() == 0.5);
  REQUIRE(floor->material->reflectivity() == 0.0);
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
                        ContainsSubstring("objects[0].type is unsupported: capsule"));
  }
  SECTION("values the domain rejects name their field") {
    const auto rejects = [](const std::string &from, const std::string &to,
                            const std::string &field) {
      std::string invalid = sceneJson;
      invalid.replace(invalid.find(from), from.size(), to);
      std::istringstream input(invalid);
      REQUIRE_THROWS_WITH(raytracer::SceneLoader().read(input),
                          ContainsSubstring(field));
    };
    rejects(R"("reflectivity": 0.6)", R"("reflectivity": -0.5)",
            "objects[0].material");
    rejects(R"("radius": 1)", R"("radius": 0)", "objects[0]");
    rejects(R"("normal": {"x": 0, "y": 1, "z": 0})",
            R"("normal": {"x": 0, "y": 0, "z": 0})", "objects[1]");
    rejects(R"("screenWidth": 2)", R"("screenWidth": 0)", "camera");
    rejects(R"("reflections": 4)", R"("reflections": -1)", "reflections");
    // Scene checks both values: the error names the two fields and the rule.
    rejects(R"("ambient": 0.1)", R"("ambient": 2)", "Scene ambient");
    rejects(R"("direction": {"x": 1, "y": -2, "z": 0})",
            R"("direction": {"x": 0, "y": 0, "z": 0})", "light direction");
  }
  SECTION("missing OBJ file") {
    std::string invalid = sceneJson;
    invalid.replace(invalid.find("\"sphere\""), 8,
                    R"("mesh", "obj": "missing-scene-model.obj")");
    std::istringstream input(invalid);
    REQUIRE_THROWS_WITH(raytracer::SceneLoader().read(input),
                        ContainsSubstring("objects[0].obj: Cannot open OBJ file"));
  }
}

TEST_CASE("SceneLoader loads OBJ paths relative to the scene and places meshes",
          "[scene_loader]") {
  using Catch::Matchers::WithinAbs;
  using raytracer::Ray;
  using raytracer::Vector;
  const auto fixture = std::filesystem::path(__FILE__).parent_path() /
                       "fixtures/placed_mesh.json";
  const auto file = raytracer::SceneLoader().load(fixture);

  const Ray placed(Vector(3.7, 0, 0), Vector(0, 0, 1));
  const auto hit = file.scene.nearestHit(placed);
  REQUIRE(hit.has_value());
  REQUIRE_THAT(hit->point.z(), WithinAbs(5.6, 1e-9));
  REQUIRE(hit->material->reflectivity() == 0.6);
  REQUIRE(hit->material->shade().r() == 0.8);

  const Ray original(Vector(1.7, 0, 0), Vector(0, 0, 1));
  REQUIRE_FALSE(file.scene.nearestHit(original).has_value());
}
