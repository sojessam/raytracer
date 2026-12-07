#include "geometry/plane.hpp"
#include "geometry/sphere.hpp"
#include "material/flat_shader.hpp"
#include "material/lambert_shader.hpp"
#include "material/mirror.hpp"
#include "math/ray.hpp"
#include "math/vector.hpp"
#include "render/camera.hpp"
#include "render/image.hpp"
#include "render/light.hpp"
#include "scene/scene.hpp"

#include <catch2/catch_test_macros.hpp>
#include <catch2/matchers/catch_matchers_floating_point.hpp>
#include <memory>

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

TEST_CASE("Camera trace calls scene nearest hit shade, returns black on miss",
          "[camera]") {
  raytracer::Camera camera;
  auto material =
      std::make_shared<raytracer::FlatShader>(raytracer::Colour(0.0, 1.0, 0.0));

  SECTION("ray hitting the sphere returns the sphere's colour") {
    raytracer::Scene scene(raytracer::Vector(0.0, 0.0, -1.0));
    scene.add(std::make_unique<raytracer::Sphere>(
        raytracer::Vector(0.0, 0.0, 5.0), 2.0, material));

    raytracer::Ray hittingRay(raytracer::Vector(0.0, 0.0, 0.0),
                              raytracer::Vector(0.0, 0.0, 1.0));
    raytracer::Colour result = camera.trace(hittingRay, scene);

    REQUIRE(result.r() == 0.0);
    REQUIRE(result.g() == 1.0);
    REQUIRE(result.b() == 0.0);
  }

  SECTION("ray missing the sphere returns black") {
    raytracer::Scene scene(raytracer::Vector(0.0, 0.0, -1.0));
    scene.add(std::make_unique<raytracer::Sphere>(
        raytracer::Vector(0.0, 0.0, 5.0), 2.0, material));

    raytracer::Ray missingRay(raytracer::Vector(0.0, 0.0, 0.0),
                              raytracer::Vector(1.0, 0.0, 0.0));
    raytracer::Colour result = camera.trace(missingRay, scene);

    REQUIRE(result.r() == 0.0);
    REQUIRE(result.g() == 0.0);
    REQUIRE(result.b() == 0.0);
  }
}

TEST_CASE("Camera renders a Scene to an Image", "[camera]") {
  raytracer::Camera camera(raytracer::Vector(0.0, 0.0, -1.0), 2.0);
  raytracer::Scene scene(raytracer::Vector(0.0, 0.0, -1.0));
  scene.add(std::make_unique<raytracer::Sphere>(
      raytracer::Vector(0.0, 0.0, 9.0), 5.0));

  raytracer::Image image = camera.render(scene, 3, 3);

  // Center pixel (1, 1) directly hits the sphere -> red
  REQUIRE(image.pixel(1, 1).r() == 1.0);
  REQUIRE(image.pixel(1, 1).g() == 0.0);
  REQUIRE(image.pixel(1, 1).b() == 0.0);

  // Corner pixel (0, 0) misses the sphere -> black
  REQUIRE(image.pixel(0, 0).r() == 0.0);
  REQUIRE(image.pixel(0, 0).g() == 0.0);
  REQUIRE(image.pixel(0, 0).b() == 0.0);
}

TEST_CASE("Camera traces and renders with LambertShader and Scene toLight",
          "[camera]") {
  raytracer::Camera camera(raytracer::Vector(0.0, 0.0, -1.0), 2.0);
  auto lambert = std::make_shared<raytracer::LambertShader>(
      raytracer::Colour(1.0, 1.0, 0.0));

  raytracer::Scene scene(raytracer::Vector(0.0, 0.0, -1.0));
  scene.add(std::make_unique<raytracer::Sphere>(
      raytracer::Vector(0.0, 0.0, 9.0), 5.0, lambert));

  raytracer::Ray centerRay(raytracer::Vector(0.0, 0.0, -1.0),
                           raytracer::Vector(0.0, 0.0, 1.0));
  raytracer::Colour shaded = camera.trace(centerRay, scene);

  REQUIRE(shaded.r() == 1.0);
  REQUIRE(shaded.g() == 1.0);
  REQUIRE(shaded.b() == 0.0);

  raytracer::Image image = camera.render(scene, 3, 3);
  REQUIRE(image.pixel(1, 1).r() == 1.0);
  REQUIRE(image.pixel(1, 1).g() == 1.0);
  REQUIRE(image.pixel(1, 1).b() == 0.0);
}

TEST_CASE("Camera renders any Shape polymorphically", "[camera]") {
  class MockShape : public raytracer::Shape {
  public:
    std::optional<raytracer::Hit> hit(const raytracer::Ray &) const override {
      return raytracer::Hit(1.0, raytracer::Vector(0, 0, 0),
                            raytracer::Vector(0, 0, -1),
                            std::make_shared<raytracer::FlatShader>(
                                raytracer::Colour(0.0, 1.0, 0.0)));
    }
  };

  raytracer::Camera camera;
  raytracer::Scene scene(raytracer::Vector(0.0, 0.0, -1.0));
  scene.add(std::make_unique<MockShape>());

  raytracer::Colour colour =
      camera.trace(raytracer::Ray(raytracer::Vector(0, 0, 0),
                                  raytracer::Vector(0, 0, 1)),
                   scene);

  REQUIRE(colour.g() == 1.0);
}

TEST_CASE("Camera trace follows the reflected ray when it hits a mirror",
          "[camera]") {
  using Catch::Matchers::WithinAbs;

  // The ray goes along +Z from the origin, hits a mirror at z = 5 and comes
  // back along -Z, where a green sphere sits behind the ray's origin.
  raytracer::Camera camera;
  raytracer::Ray ray(raytracer::Vector(0.0, 0.0, 0.0),
                     raytracer::Vector(0.0, 0.0, 1.0));
  auto green =
      std::make_shared<raytracer::FlatShader>(raytracer::Colour(0.0, 1.0, 0.0));

  SECTION("a perfect mirror shows the green sphere behind the ray's origin") {
    raytracer::Scene scene(raytracer::Vector(0.0, 0.0, -1.0));
    scene.add(std::make_unique<raytracer::Plane>(
        raytracer::Vector(0.0, 0.0, 5.0), raytracer::Vector(0.0, 0.0, -1.0),
        std::make_shared<raytracer::Mirror>(1.0)));
    scene.add(std::make_unique<raytracer::Sphere>(
        raytracer::Vector(0.0, 0.0, -5.0), 1.0, green));

    raytracer::Colour colour = camera.trace(ray, scene);

    REQUIRE_THAT(colour.r(), WithinAbs(0.0, 1e-9));
    REQUIRE_THAT(colour.g(), WithinAbs(1.0, 1e-9));
    REQUIRE_THAT(colour.b(), WithinAbs(0.0, 1e-9));
  }

  SECTION("a half mirror shows half of what it sees") {
    raytracer::Scene scene(raytracer::Vector(0.0, 0.0, -1.0));
    scene.add(std::make_unique<raytracer::Plane>(
        raytracer::Vector(0.0, 0.0, 5.0), raytracer::Vector(0.0, 0.0, -1.0),
        std::make_shared<raytracer::Mirror>(0.5)));
    scene.add(std::make_unique<raytracer::Sphere>(
        raytracer::Vector(0.0, 0.0, -5.0), 1.0, green));

    raytracer::Colour colour = camera.trace(ray, scene);

    REQUIRE_THAT(colour.g(), WithinAbs(0.5, 1e-9));
  }

  SECTION("two facing mirrors stop bouncing and return black") {
    raytracer::Scene scene(raytracer::Vector(0.0, 0.0, -1.0));
    auto mirror = std::make_shared<raytracer::Mirror>(1.0);
    scene.add(std::make_unique<raytracer::Plane>(
        raytracer::Vector(0.0, 0.0, 5.0), raytracer::Vector(0.0, 0.0, -1.0),
        mirror));
    scene.add(std::make_unique<raytracer::Plane>(
        raytracer::Vector(0.0, 0.0, -5.0), raytracer::Vector(0.0, 0.0, 1.0),
        mirror));

    raytracer::Colour colour = camera.trace(ray, scene);

    REQUIRE(colour.r() == 0.0);
    REQUIRE(colour.g() == 0.0);
    REQUIRE(colour.b() == 0.0);
  }
}
