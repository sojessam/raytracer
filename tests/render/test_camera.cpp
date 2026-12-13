#include "math/ray.hpp"
#include "math/vector.hpp"
#include "render/camera.hpp"

#include <catch2/catch_test_macros.hpp>
#include <catch2/matchers/catch_matchers_floating_point.hpp>
#include <stdexcept>

namespace {

// A camera ray has a unit direction (RFC 02, 2.5): along (x, y, z).
void requireDirection(const raytracer::Ray &ray, double x, double y, double z) {
  using Catch::Matchers::WithinAbs;
  const raytracer::Vector expected = raytracer::Vector(x, y, z).normalised();
  REQUIRE_THAT(ray.direction().x(), WithinAbs(expected.x(), 1e-12));
  REQUIRE_THAT(ray.direction().y(), WithinAbs(expected.y(), 1e-12));
  REQUIRE_THAT(ray.direction().z(), WithinAbs(expected.z(), 1e-12));
}

} // namespace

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

  requireDirection(raytracer::Ray(eye, middle), 3.0, 0.0, 0.0);
  requireDirection(raytracer::Ray(eye, topRight), 3.0, 1.0, -1.0);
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

  SECTION("pixel (2, 1) in the center goes along (0, 0, 1)") {
    raytracer::Ray ray = camera.rayThroughPixel(2, 1, width, height);
    requireDirection(ray, 0.0, 0.0, 1.0);
  }

  SECTION("pixel (4, 0) top right goes along (2, 1, 1)") {
    raytracer::Ray ray = camera.rayThroughPixel(4, 0, width, height);
    requireDirection(ray, 2.0, 1.0, 1.0);
  }

  SECTION("pixel (0, 2) bottom left goes along (-2, -1, 1)") {
    raytracer::Ray ray = camera.rayThroughPixel(0, 2, width, height);
    requireDirection(ray, -2.0, -1.0, 1.0);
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

    requireDirection(ray, -255.5 / 256.0, 127.5 / 256.0, 1.0);
  }

  SECTION("pixel (511, 255) bottom right") {
    raytracer::Ray ray = camera.rayThroughPixel(511, 255, width, height);
    requireDirection(ray, 255.5 / 256.0, -127.5 / 256.0, 1.0);
  }

  SECTION("center-adjacent pixels (255, 127) and (256, 128) are symmetric") {
    raytracer::Ray rayLeftTop = camera.rayThroughPixel(255, 127, width, height);
    raytracer::Ray rayRightBottom =
        camera.rayThroughPixel(256, 128, width, height);

    requireDirection(rayLeftTop, -0.5 / 256.0, 0.5 / 256.0, 1.0);

    requireDirection(rayRightBottom, 0.5 / 256.0, -0.5 / 256.0, 1.0);
  }
}

TEST_CASE("Camera rays of the client's set-1 follow RFC 02", "[camera]") {
  // 1920 x 1080, eye (0, 0, -1), screenCentre (0, 0, 0), screenWidth 1.
  const raytracer::Camera camera(raytracer::Vector(0, 0, -1),
                                 raytracer::Vector(0, 0, 0), 1.0);

  requireDirection(camera.rayThroughPixel(0, 0, 1920, 1080),
                   -0.499739583333, 0.280989583333, 1);
  requireDirection(camera.rayThroughPixel(1919, 1079, 1920, 1080),
                   0.499739583333, -0.280989583333, 1);
  // The top-left pixel of the red cube's front face.
  requireDirection(camera.rayThroughPixel(1368, 300, 1920, 1080),
                   0.212760416667, 0.124739583333, 1);
}
