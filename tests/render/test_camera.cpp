#include "math/ray.hpp"
#include "math/vector.hpp"
#include "render/camera.hpp"

#include <catch2/catch_test_macros.hpp>
#include <stdexcept>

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

TEST_CASE("Camera faces positive Z by default", "[camera]") {
  raytracer::Camera camera(raytracer::Vector(3.0, -2.0, 7.0));

  REQUIRE(camera.direction().x() == 0.0);
  REQUIRE(camera.direction().y() == 0.0);
  REQUIRE(camera.direction().z() == 1.0);
}

TEST_CASE("Camera projects pixels in the plane facing its screen centre",
          "[camera]") {
  const raytracer::Vector eye(1, 2, 3);
  const raytracer::Camera camera(eye, raytracer::Vector(4, 2, 3), 3);
  const auto middle = camera.rayThroughPixel(1, 1, 3, 3).direction();
  const auto topRight = camera.rayThroughPixel(2, 0, 3, 3).direction();

  REQUIRE(middle.x() == 3.0);
  REQUIRE(middle.y() == 0.0);
  REQUIRE(middle.z() == 0.0);
  REQUIRE(topRight.x() == 3.0);
  REQUIRE(topRight.y() == 1.0);
  REQUIRE(topRight.z() == -1.0);
  REQUIRE_THROWS_AS(raytracer::Camera(eye, eye, 3), std::invalid_argument);
}

TEST_CASE("Camera refuses to look straight up or down", "[camera]") {
  const raytracer::Vector eye(1, 2, 3);

  REQUIRE_THROWS_AS(raytracer::Camera(eye, raytracer::Vector(1, 5, 3), 1),
                    std::invalid_argument);
  REQUIRE_THROWS_AS(raytracer::Camera(eye, raytracer::Vector(1, -5, 3), 1),
                    std::invalid_argument);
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

TEST_CASE("Camera has a default screen width of 2.0", "[camera]") {
  raytracer::Camera camera;
  REQUIRE(camera.screenWidth() == 2.0);
}

TEST_CASE("Camera ray through pixel generates correct ray", "[camera]") {
  raytracer::Camera camera(raytracer::Vector(0.0, 0.0, -1.0), 5.0);
  const int width = 5;
  const int height = 3;

  SECTION("pixel (2, 1) in the center has direction (0, 0, 1)") {
    raytracer::Ray ray = camera.rayThroughPixel(2, 1, width, height);
    REQUIRE(ray.direction().x() == 0.0);
    REQUIRE(ray.direction().y() == 0.0);
    REQUIRE(ray.direction().z() == 1.0);
  }

  SECTION("pixel (4, 0) top right has direction (2, 1, 1)") {
    raytracer::Ray ray = camera.rayThroughPixel(4, 0, width, height);
    REQUIRE(ray.direction().x() == 2.0);
    REQUIRE(ray.direction().y() == 1.0);
    REQUIRE(ray.direction().z() == 1.0);
  }

  SECTION("pixel (0, 2) bottom left has direction (-2, -1, 1)") {
    raytracer::Ray ray = camera.rayThroughPixel(0, 2, width, height);
    REQUIRE(ray.direction().x() == -2.0);
    REQUIRE(ray.direction().y() == -1.0);
    REQUIRE(ray.direction().z() == 1.0);
  }
}

TEST_CASE("Camera ray through pixel with screen width 2, image 512x256",
          "[camera]") {
  raytracer::Camera camera(raytracer::Vector(0.0, 0.0, -1.0), 2.0);
  const int width = 512;
  const int height = 256;

  SECTION("pixel (0, 0) top left") {
    raytracer::Ray ray = camera.rayThroughPixel(0, 0, width, height);
    REQUIRE(ray.origin().x() == 0.0);
    REQUIRE(ray.origin().y() == 0.0);
    REQUIRE(ray.origin().z() == -1.0);

    REQUIRE(ray.direction().x() == -255.5 / 256.0);
    REQUIRE(ray.direction().y() == 127.5 / 256.0);
    REQUIRE(ray.direction().z() == 1.0);
  }

  SECTION("pixel (511, 255) bottom right") {
    raytracer::Ray ray = camera.rayThroughPixel(511, 255, width, height);
    REQUIRE(ray.direction().x() == 255.5 / 256.0);
    REQUIRE(ray.direction().y() == -127.5 / 256.0);
    REQUIRE(ray.direction().z() == 1.0);
  }

  SECTION("center-adjacent pixels (255, 127) and (256, 128) are symmetric") {
    raytracer::Ray rayLeftTop = camera.rayThroughPixel(255, 127, width, height);
    raytracer::Ray rayRightBottom =
        camera.rayThroughPixel(256, 128, width, height);

    REQUIRE(rayLeftTop.direction().x() == -0.5 / 256.0);
    REQUIRE(rayLeftTop.direction().y() == 0.5 / 256.0);
    REQUIRE(rayLeftTop.direction().z() == 1.0);

    REQUIRE(rayRightBottom.direction().x() == 0.5 / 256.0);
    REQUIRE(rayRightBottom.direction().y() == -0.5 / 256.0);
    REQUIRE(rayRightBottom.direction().z() == 1.0);
  }
}
