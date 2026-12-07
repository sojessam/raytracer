#include "geometry/plane.hpp"
#include "geometry/sphere.hpp"
#include "material/flat_shader.hpp"
#include "material/lambert_shader.hpp"
#include "material/mirror.hpp"
#include "math/ray.hpp"
#include "math/vector.hpp"
#include "render/camera.hpp"
#include "render/image.hpp"
#include "render/ray_tracer.hpp"
#include "scene/scene.hpp"

#include <catch2/catch_test_macros.hpp>
#include <catch2/matchers/catch_matchers_floating_point.hpp>
#include <memory>

TEST_CASE("RayTracer shades a hit and returns black on a miss", "[ray_tracer]") {
  raytracer::RayTracer tracer;
  auto material =
      std::make_shared<raytracer::FlatShader>(raytracer::Colour(0.0, 1.0, 0.0));

  SECTION("ray hitting the sphere returns the sphere's colour") {
    raytracer::Scene scene(raytracer::Vector(0.0, 0.0, -1.0));
    scene.add(std::make_unique<raytracer::Sphere>(
        raytracer::Vector(0.0, 0.0, 5.0), 2.0, material));

    raytracer::Ray hittingRay(raytracer::Vector(0.0, 0.0, 0.0),
                              raytracer::Vector(0.0, 0.0, 1.0));
    raytracer::Colour result = tracer.trace(hittingRay, scene);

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
    raytracer::Colour result = tracer.trace(missingRay, scene);

    REQUIRE(result.r() == 0.0);
    REQUIRE(result.g() == 0.0);
    REQUIRE(result.b() == 0.0);
  }
}

TEST_CASE("RayTracer renders a Scene to an Image", "[ray_tracer]") {
  raytracer::RayTracer tracer;
  raytracer::Camera camera(raytracer::Vector(0.0, 0.0, -1.0), 2.0);
  raytracer::Scene scene(raytracer::Vector(0.0, 0.0, -1.0));
  scene.add(std::make_unique<raytracer::Sphere>(
      raytracer::Vector(0.0, 0.0, 9.0), 5.0));

  raytracer::Image image = tracer.render(camera, scene, 3, 3);

  // Center pixel (1, 1) directly hits the sphere -> red
  REQUIRE(image.pixel(1, 1).r() == 1.0);
  REQUIRE(image.pixel(1, 1).g() == 0.0);
  REQUIRE(image.pixel(1, 1).b() == 0.0);

  // Corner pixel (0, 0) misses the sphere -> black
  REQUIRE(image.pixel(0, 0).r() == 0.0);
  REQUIRE(image.pixel(0, 0).g() == 0.0);
  REQUIRE(image.pixel(0, 0).b() == 0.0);
}

TEST_CASE("RayTracer uses the scene light for Lambert shading", "[ray_tracer]") {
  raytracer::RayTracer tracer;
  raytracer::Camera camera(raytracer::Vector(0.0, 0.0, -1.0), 2.0);
  auto lambert = std::make_shared<raytracer::LambertShader>(
      raytracer::Colour(1.0, 1.0, 0.0));

  raytracer::Scene scene(raytracer::Vector(0.0, 0.0, -1.0));
  scene.add(std::make_unique<raytracer::Sphere>(
      raytracer::Vector(0.0, 0.0, 9.0), 5.0, lambert));

  raytracer::Ray centerRay(raytracer::Vector(0.0, 0.0, -1.0),
                           raytracer::Vector(0.0, 0.0, 1.0));
  raytracer::Colour shaded = tracer.trace(centerRay, scene);

  REQUIRE(shaded.r() == 1.0);
  REQUIRE(shaded.g() == 1.0);
  REQUIRE(shaded.b() == 0.0);

  raytracer::Image image = tracer.render(camera, scene, 3, 3);
  REQUIRE(image.pixel(1, 1).r() == 1.0);
  REQUIRE(image.pixel(1, 1).g() == 1.0);
  REQUIRE(image.pixel(1, 1).b() == 0.0);
}

TEST_CASE("RayTracer traces any Shape polymorphically", "[ray_tracer]") {
  class MockShape : public raytracer::Shape {
  public:
    std::optional<raytracer::Hit> hit(const raytracer::Ray &) const override {
      return raytracer::Hit(1.0, raytracer::Vector(0, 0, 0),
                            raytracer::Vector(0, 0, -1),
                            std::make_shared<raytracer::FlatShader>(
                                raytracer::Colour(0.0, 1.0, 0.0)));
    }
  };

  raytracer::RayTracer tracer;
  raytracer::Scene scene(raytracer::Vector(0.0, 0.0, -1.0));
  scene.add(std::make_unique<MockShape>());

  raytracer::Ray ray(raytracer::Vector(0, 0, 0), raytracer::Vector(0, 0, 1));
  raytracer::Colour colour = tracer.trace(ray, scene);

  REQUIRE(colour.g() == 1.0);
}

TEST_CASE("RayTracer follows reflected rays", "[ray_tracer]") {
  using Catch::Matchers::WithinAbs;

  // The ray goes along +Z from the origin, hits a mirror at z = 5 and comes
  // back along -Z, where a green sphere sits behind the ray's origin.
  raytracer::RayTracer tracer;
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

    raytracer::Colour colour = tracer.trace(ray, scene);

    REQUIRE_THAT(colour.r(), WithinAbs(0.0, 1e-9));
    REQUIRE_THAT(colour.g(), WithinAbs(1.0, 1e-9));
    REQUIRE_THAT(colour.b(), WithinAbs(0.0, 1e-9));

    raytracer::Colour withoutBounces = tracer.trace(ray, scene, 0);

    REQUIRE(withoutBounces.r() == 0.0);
    REQUIRE(withoutBounces.g() == 0.0);
    REQUIRE(withoutBounces.b() == 0.0);
  }

  SECTION("a half mirror shows half of what it sees") {
    raytracer::Scene scene(raytracer::Vector(0.0, 0.0, -1.0));
    scene.add(std::make_unique<raytracer::Plane>(
        raytracer::Vector(0.0, 0.0, 5.0), raytracer::Vector(0.0, 0.0, -1.0),
        std::make_shared<raytracer::Mirror>(0.5)));
    scene.add(std::make_unique<raytracer::Sphere>(
        raytracer::Vector(0.0, 0.0, -5.0), 1.0, green));

    raytracer::Colour colour = tracer.trace(ray, scene);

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

    raytracer::Colour colour = tracer.trace(ray, scene);

    REQUIRE(colour.r() == 0.0);
    REQUIRE(colour.g() == 0.0);
    REQUIRE(colour.b() == 0.0);
  }
}

TEST_CASE("RayTracer uses the configured background and reflection limit",
          "[ray_tracer]") {
  using namespace raytracer;
  const Colour sky(0.25, 0.5, 0.75);
  const Ray ray(Vector(), Vector(0, 0, 1));
  Scene scene(Vector(0, 0, -1));

  REQUIRE(RayTracer(sky, 0).trace(ray, scene).b() == 0.75);
  scene.add(std::make_unique<Plane>(Vector(0, 0, 5), Vector(0, 0, -1),
                                    std::make_shared<Mirror>()));

  REQUIRE(RayTracer(sky, 0).trace(ray, scene).b() == 0.0);
  REQUIRE(RayTracer(sky, 1).trace(ray, scene).b() == 0.75);
}

TEST_CASE("RayTracer shades only surfaces that can see the sun",
          "[ray_tracer]") {
  raytracer::RayTracer tracer;
  auto white = std::make_shared<raytracer::LambertShader>(
      raytracer::Colour(1.0, 1.0, 1.0));
  auto mirror = std::make_shared<raytracer::Mirror>();
  const raytracer::Ray primary(raytracer::Vector(), raytracer::Vector(0, 0, 1));

  SECTION("the receiver does not shadow itself") {
    raytracer::Scene scene(raytracer::Vector(0, 1, -1));
    scene.add(std::make_unique<raytracer::Plane>(
        raytracer::Vector(0, 0, 5), raytracer::Vector(0, 0, -1), white));

    REQUIRE(tracer.trace(primary, scene).r() > 0.0);
  }

  SECTION("a mirror between the receiver and the sun casts a shadow") {
    raytracer::Scene scene(raytracer::Vector(0, 1, -1));
    scene.add(std::make_unique<raytracer::Plane>(
        raytracer::Vector(0, 0, 5), raytracer::Vector(0, 0, -1), white));
    scene.add(std::make_unique<raytracer::Sphere>(
        raytracer::Vector(0, 2, 3), 0.5, mirror));

    REQUIRE(tracer.trace(primary, scene).r() == 0.0);
  }

  SECTION("an occluded surface keeps its ambient light") {
    raytracer::Scene scene(raytracer::Vector(0, 1, -1), 0.2);
    scene.add(std::make_unique<raytracer::Plane>(
        raytracer::Vector(0, 0, 5), raytracer::Vector(0, 0, -1), white));
    scene.add(std::make_unique<raytracer::Sphere>(
        raytracer::Vector(0, 2, 3), 0.5, white));

    REQUIRE_THAT(tracer.trace(primary, scene).r(),
                 Catch::Matchers::WithinAbs(0.2, 1e-9));
  }

  SECTION("a reflected ray sees the receiver in shadow") {
    raytracer::Scene scene(raytracer::Vector(0, 1, 1));
    scene.add(std::make_unique<raytracer::Sphere>(
        raytracer::Vector(0, 0, 5), 1.0, mirror));
    scene.add(std::make_unique<raytracer::Plane>(
        raytracer::Vector(0, 0, -5), raytracer::Vector(0, 0, 1), white));

    REQUIRE(tracer.trace(primary, scene).r() > 0.0);

    scene.add(std::make_unique<raytracer::Sphere>(
        raytracer::Vector(0, 2, -3), 0.5, white));

    REQUIRE(tracer.trace(primary, scene).r() == 0.0);
  }
}
