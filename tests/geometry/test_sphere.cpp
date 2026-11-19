#include "geometry/sphere.hpp"
#include "material/flat_shader.hpp"
#include "math/ray.hpp"
#include "math/vector.hpp"
#include "render/colour.hpp"

#include <catch2/catch_test_macros.hpp>
#include <memory>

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

TEST_CASE("Sphere ray intersection", "[sphere]") {
  Sphere sphere(Vector(0.0, 0.0, 9.0), 5.0);

  SECTION("ray through the center hits") {
    Ray ray(Vector(0.0, 0.0, -1.0), Vector(0.0, 0.0, 1.0));
    REQUIRE(sphere.hit(ray));
  }

  SECTION("ray offset beyond the radius misses") {
    Ray ray(Vector(10.0, 0.0, -1.0), Vector(0.0, 0.0, 1.0));
    REQUIRE_FALSE(sphere.hit(ray));
  }

  SECTION("sphere behind the ray origin is missed") {
    Ray ray(Vector(0.0, 0.0, 20.0), Vector(0.0, 0.0, 1.0));
    REQUIRE_FALSE(sphere.hit(ray));
  }

  SECTION("tangent ray (delta == 0) hits") {
    Ray ray(Vector(5.0, 0.0, -1.0), Vector(0.0, 0.0, 1.0));
    REQUIRE(sphere.hit(ray));
  }

  SECTION("ray starting inside the sphere hits") {
    Ray ray(Vector(0.0, 0.0, 9.0), Vector(0.0, 0.0, 1.0));
    REQUIRE(sphere.hit(ray));
  }

  SECTION("non-normalised direction still misses when offset beyond radius") {
    Ray ray(Vector(6.0, 0.0, -1.0), Vector(0.0, 0.0, 2.0));
    REQUIRE_FALSE(sphere.hit(ray));
  }
}

TEST_CASE("Sphere hit by an off-axis diagonal ray", "[sphere]") {
  Sphere sphere(Vector(5.0, 5.0, 5.0), 1.0);
  Ray ray(Vector(0.0, 0.0, 0.0), Vector(1.0, 1.0, 1.0));

  REQUIRE(sphere.hit(ray));
}
