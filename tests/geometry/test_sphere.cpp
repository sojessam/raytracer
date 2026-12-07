#include "geometry/shape.hpp"
#include "geometry/sphere.hpp"
#include "material/flat_shader.hpp"
#include "math/ray.hpp"
#include "math/vector.hpp"
#include "render/colour.hpp"

#include <catch2/catch_test_macros.hpp>
#include <catch2/matchers/catch_matchers_floating_point.hpp>
#include <limits>
#include <memory>
#include <stdexcept>

using Catch::Matchers::WithinAbs;
using raytracer::Colour;
using raytracer::FlatShader;
using raytracer::Ray;
using raytracer::Sphere;
using raytracer::Vector;

TEST_CASE("Sphere stores its center and radius, and defaults to red material",
          "[sphere]") {
  Sphere sphere(Vector(1.0, 2.0, 3.0), 5.5);

  REQUIRE(sphere.center().x() == 1.0);
  REQUIRE(sphere.center().y() == 2.0);
  REQUIRE(sphere.center().z() == 3.0);
  REQUIRE(sphere.radius() == 5.5);

  Colour shadeColour = sphere.material().shade();
  REQUIRE(shadeColour.r() == 1.0);
  REQUIRE(shadeColour.g() == 0.0);
  REQUIRE(shadeColour.b() == 0.0);
}

TEST_CASE("Sphere accepts and stores a custom material", "[sphere]") {
  auto material = std::make_shared<FlatShader>(Colour(0.0, 1.0, 0.0));
  Sphere sphere(Vector(1.0, 2.0, 3.0), 5.5, material);

  Colour shadeColour = sphere.material().shade();
  REQUIRE(shadeColour.r() == 0.0);
  REQUIRE(shadeColour.g() == 1.0);
  REQUIRE(shadeColour.b() == 0.0);
}

TEST_CASE("Sphere ray intersection returns HitInfo", "[sphere]") {
  auto material = std::make_shared<FlatShader>(Colour(1.0, 0.0, 0.0));
  Sphere sphere(Vector(0.0, 0.0, 9.0), 5.0, material);

  SECTION("ray through the center hits and returns correct HitInfo") {
    Ray ray(Vector(0.0, 0.0, -1.0), Vector(0.0, 0.0, 1.0));
    auto hitInfo = sphere.hit(ray);

    REQUIRE(hitInfo.has_value());
    REQUIRE_THAT(hitInfo->t, WithinAbs(5.0, 1e-9));
    REQUIRE_THAT(hitInfo->point.x(), WithinAbs(0.0, 1e-9));
    REQUIRE_THAT(hitInfo->point.y(), WithinAbs(0.0, 1e-9));
    REQUIRE_THAT(hitInfo->point.z(), WithinAbs(4.0, 1e-9));

    REQUIRE_THAT(hitInfo->normal.x(), WithinAbs(0.0, 1e-9));
    REQUIRE_THAT(hitInfo->normal.y(), WithinAbs(0.0, 1e-9));
    REQUIRE_THAT(hitInfo->normal.z(), WithinAbs(-1.0, 1e-9));

    REQUIRE(hitInfo->material == material);
  }

  SECTION("chooses the lowest positive t when both t1 and t2 are positive") {
    Ray ray(Vector(0.0, 0.0, 0.0), Vector(0.0, 0.0, 1.0));
    auto hitInfo = sphere.hit(ray);

    REQUIRE(hitInfo.has_value());
    REQUIRE_THAT(hitInfo->t, WithinAbs(4.0, 1e-9));
    REQUIRE_THAT(hitInfo->point.z(), WithinAbs(4.0, 1e-9));
  }

  SECTION("ray offset beyond the radius misses") {
    Ray ray(Vector(10.0, 0.0, -1.0), Vector(0.0, 0.0, 1.0));
    REQUIRE_FALSE(sphere.hit(ray).has_value());
  }

  SECTION("sphere behind the ray origin is missed") {
    Ray ray(Vector(0.0, 0.0, 20.0), Vector(0.0, 0.0, 1.0));
    REQUIRE_FALSE(sphere.hit(ray).has_value());
  }

  SECTION("tangent ray (delta == 0) hits and computes outward normal") {
    Ray ray(Vector(5.0, 0.0, -1.0), Vector(0.0, 0.0, 1.0));
    auto hitInfo = sphere.hit(ray);

    REQUIRE(hitInfo.has_value());
    REQUIRE_THAT(hitInfo->point.x(), WithinAbs(5.0, 1e-9));
    REQUIRE_THAT(hitInfo->point.y(), WithinAbs(0.0, 1e-9));
    REQUIRE_THAT(hitInfo->point.z(), WithinAbs(9.0, 1e-9));

    REQUIRE_THAT(hitInfo->normal.x(), WithinAbs(1.0, 1e-9));
    REQUIRE_THAT(hitInfo->normal.y(), WithinAbs(0.0, 1e-9));
    REQUIRE_THAT(hitInfo->normal.z(), WithinAbs(0.0, 1e-9));
  }

  SECTION("ray starting inside the sphere hits at closest positive t") {
    Ray ray(Vector(0.0, 0.0, 9.0), Vector(0.0, 0.0, 1.0));
    auto hitInfo = sphere.hit(ray);

    REQUIRE(hitInfo.has_value());
    REQUIRE_THAT(hitInfo->point.x(), WithinAbs(0.0, 1e-9));
    REQUIRE_THAT(hitInfo->point.y(), WithinAbs(0.0, 1e-9));
    REQUIRE_THAT(hitInfo->point.z(), WithinAbs(14.0, 1e-9));

    REQUIRE_THAT(hitInfo->normal.x(), WithinAbs(0.0, 1e-9));
    REQUIRE_THAT(hitInfo->normal.y(), WithinAbs(0.0, 1e-9));
    REQUIRE_THAT(hitInfo->normal.z(), WithinAbs(1.0, 1e-9));
  }

  SECTION("ray starting inside a sphere around the eye hits on the far side") {
    Sphere aroundEye(Vector(0.0, 0.0, 1.0), 5.0, material);
    Ray ray(Vector(0.0, 0.0, -1.0), Vector(0.0, 0.0, 1.0));
    auto hitInfo = aroundEye.hit(ray);

    REQUIRE(hitInfo.has_value());
    REQUIRE_THAT(hitInfo->t, WithinAbs(7.0, 1e-9));

    REQUIRE_THAT(hitInfo->point.x(), WithinAbs(0.0, 1e-9));
    REQUIRE_THAT(hitInfo->point.y(), WithinAbs(0.0, 1e-9));
    REQUIRE_THAT(hitInfo->point.z(), WithinAbs(6.0, 1e-9));

    REQUIRE_THAT(hitInfo->normal.x(), WithinAbs(0.0, 1e-9));
    REQUIRE_THAT(hitInfo->normal.y(), WithinAbs(0.0, 1e-9));
    REQUIRE_THAT(hitInfo->normal.z(), WithinAbs(1.0, 1e-9));
  }

  SECTION("non-normalised direction still misses when offset beyond radius") {
    Ray ray(Vector(6.0, 0.0, -1.0), Vector(0.0, 0.0, 2.0));
    REQUIRE_FALSE(sphere.hit(ray).has_value());
  }
}

TEST_CASE("Sphere hit by an off-axis diagonal ray", "[sphere]") {
  Sphere sphere(Vector(5.0, 5.0, 5.0), 1.0);
  Ray ray(Vector(0.0, 0.0, 0.0), Vector(1.0, 1.0, 1.0));

  REQUIRE(sphere.hit(ray).has_value());
}

TEST_CASE("Sphere implements Shape interface", "[sphere]") {
  Sphere sphere(Vector(0.0, 0.0, 5.0), 1.0);
  const raytracer::Shape &shape = sphere;

  Ray ray(Vector(0.0, 0.0, 0.0), Vector(0.0, 0.0, 1.0));
  auto hitInfo = shape.hit(ray);
  REQUIRE(hitInfo.has_value());
  REQUIRE_THAT(hitInfo->t, WithinAbs(4.0, 1e-9));
}

TEST_CASE("Sphere rejects a radius that is not positive and finite", "[sphere]") {
  REQUIRE_THROWS_AS(Sphere(Vector(), 0.0), std::invalid_argument);
  REQUIRE_THROWS_AS(Sphere(Vector(), -1.0), std::invalid_argument);
  REQUIRE_THROWS_AS(Sphere(Vector(), std::numeric_limits<double>::infinity()),
                    std::invalid_argument);
}
