#include "io/read_file.hpp"
#include "net/base64.hpp"
#include "net/scene_message.hpp"

#include <catch2/catch_test_macros.hpp>
#include <catch2/matchers/catch_matchers_string.hpp>

#include <filesystem>
#include <fstream>
#include <string>

using Catch::Matchers::ContainsSubstring;
using raytracer::Message;

namespace {

const auto fixtures = std::filesystem::path(__FILE__).parent_path().parent_path() / "io/fixtures";

const std::string twoMeshes = R"({
  "image": {"width": 8, "height": 4},
  "camera": {"eye": {"x": 0, "y": 0, "z": -1}, "screenCentre": {"x": 0, "y": 0, "z": 0},
             "screenWidth": 2},
  "reflections": 0, "ambient": 0.1, "background": {"r": 0, "g": 0, "b": 1},
  "sun": {"direction": {"x": 0, "y": -1, "z": 1}},
  "objects": [
    {"type": "mesh", "obj": "models/pyramid.obj", "position": {"x": 0, "y": 0, "z": 0},
     "material": {"colour": {"r": 1, "g": 0, "b": 0}, "reflectivity": 0}},
    {"type": "mesh", "obj": "models/pyramid.obj", "position": {"x": 3, "y": 0, "z": 0},
     "material": {"colour": {"r": 0, "g": 1, "b": 0}, "reflectivity": 0}}
  ]
})";

} // namespace

TEST_CASE("sceneMessage carries the scene file and each model once", "[net]") {
  const auto scenePath = fixtures / "two_meshes.json";
  std::ofstream(scenePath) << twoMeshes;

  const Message message = raytracer::sceneMessage(scenePath);
  std::filesystem::remove(scenePath);

  REQUIRE(message["type"] == "scene");
  REQUIRE(raytracer::decodeBase64(message["scene"].get<std::string>()) == twoMeshes);
  REQUIRE(message["files"].size() == 1);
  REQUIRE(message["files"][0]["path"] == "models/pyramid.obj");
  REQUIRE(raytracer::decodeBase64(message["files"][0]["bytes"].get<std::string>()) ==
          raytracer::readFile(fixtures / "models/pyramid.obj"));
}

TEST_CASE("sceneMessage refuses a scene part 01 refuses", "[net]") {
  REQUIRE_THROWS_WITH(raytracer::sceneMessage(fixtures / "no-such-scene.json"),
                      ContainsSubstring("Cannot open"));
}

TEST_CASE("readSceneMessage reads the scene with the models it carries", "[net]") {
  const Message message = raytracer::sceneMessage(fixtures / "placed_mesh.json");

  const auto file = raytracer::readSceneMessage(message);

  REQUIRE(file.width == 64);
  REQUIRE(file.height == 32);
}

TEST_CASE("readSceneMessage refuses a scene it cannot use", "[net]") {
  Message message = raytracer::sceneMessage(fixtures / "placed_mesh.json");

  SECTION("a model that isn't in the message") {
    message["files"] = Message::array();
    REQUIRE_THROWS_WITH(raytracer::readSceneMessage(message),
                        ContainsSubstring("no file models/pyramid.obj"));
  }
  SECTION("a scene that isn't base64") {
    message["scene"] = "not base64!";
    REQUIRE_THROWS_WITH(raytracer::readSceneMessage(message), ContainsSubstring("base64"));
  }
  SECTION("an unknown field: part 01 rules, not part 03") {
    message["scene"] = raytracer::encodeBase64(R"({"verison": "1.0"})");
    REQUIRE_THROWS_WITH(raytracer::readSceneMessage(message),
                        ContainsSubstring("verison is not a known field"));
  }
}
