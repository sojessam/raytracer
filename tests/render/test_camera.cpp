#include "math/ray.hpp"
#include "math/vector.hpp"
#include "render/camera.hpp"

#include <catch2/catch_test_macros.hpp>

TEST_CASE("Camera defaults to the origin", "[camera]") {
  raytracer::Camera camera;

  REQUIRE(camera.position().x() == 0.0);
  REQUIRE(camera.position().y() == 0.0);
  REQUIRE(camera.position().z() == 0.0);
}

TEST_CASE("Camera stores its position", "[camera]") {
  raytracer::Camera camera(raytracer::Vector(0.0, 1.0, -5.0));

  REQUIRE(camera.position().x() == 0.0);
  REQUIRE(camera.position().y() == 1.0);
  REQUIRE(camera.position().z() == -5.0);
}

TEST_CASE("Camera always faces the positive Z axis", "[camera]") {
  raytracer::Camera camera(raytracer::Vector(3.0, -2.0, 7.0));

  REQUIRE(camera.direction().x() == 0.0);
  REQUIRE(camera.direction().y() == 0.0);
  REQUIRE(camera.direction().z() == 1.0);
}

TEST_CASE("Camera ray through center starts at the camera, along its direction",
          "[camera]") {
  raytracer::Camera camera(raytracer::Vector(0.0, 0.0, -1.0));
  raytracer::Ray ray = camera.rayThroughCenter();

  REQUIRE(ray.origin().x() == 0.0);
  REQUIRE(ray.origin().y() == 0.0);
  REQUIRE(ray.origin().z() == -1.0);
  REQUIRE(ray.direction().x() == camera.direction().x());
  REQUIRE(ray.direction().y() == camera.direction().y());
  REQUIRE(ray.direction().z() == camera.direction().z());
}
