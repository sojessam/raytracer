#include "geometry/hit_info.hpp"
#include "material/lambert_shader.hpp"
#include "material/material.hpp"
#include "math/vector.hpp"
#include "render/colour.hpp"
#include "render/light.hpp"

#include <catch2/catch_test_macros.hpp>
#include <catch2/matchers/catch_matchers_floating_point.hpp>
#include <cmath>
#include <memory>

using Catch::Matchers::WithinAbs;
using raytracer::Colour;
using raytracer::HitInfo;
using raytracer::LambertShader;
using raytracer::Light;
using raytracer::Material;
using raytracer::Vector;

TEST_CASE("LambertShader stores its base colour", "[material]") {
  Colour yellow(1.0, 1.0, 0.0);
  LambertShader shader(yellow);

  REQUIRE(shader.colour().r() == 1.0);
  REQUIRE(shader.colour().g() == 1.0);
  REQUIRE(shader.colour().b() == 0.0);
}

TEST_CASE("LambertShader calculates diffuse reflection based on surface normal "
          "and light direction",
          "[material]") {
  Colour yellow(1.0, 1.0, 0.0);
  LambertShader shader(yellow);

  Vector hitPoint(0.0, 0.0, 0.0);
  Vector normal(0.0, 1.0, 0.0); // Surface facing upward (+Y)
  HitInfo hit(hitPoint, normal, nullptr);

  SECTION("light directly facing the surface normal (dot == 1.0)") {
    Light light(Vector(0.0, 10.0, 0.0), Colour(1.0, 1.0, 1.0));
    Colour shaded = shader.shade(hit, light);

    REQUIRE_THAT(shaded.r(), WithinAbs(1.0, 1e-9));
    REQUIRE_THAT(shaded.g(), WithinAbs(1.0, 1e-9));
    REQUIRE_THAT(shaded.b(), WithinAbs(0.0, 1e-9));
  }

  SECTION("light perpendicular to the surface normal (dot == 0.0)") {
    Light light(Vector(10.0, 0.0, 0.0), Colour(1.0, 1.0, 1.0));
    Colour shaded = shader.shade(hit, light);

    REQUIRE_THAT(shaded.r(), WithinAbs(0.0, 1e-9));
    REQUIRE_THAT(shaded.g(), WithinAbs(0.0, 1e-9));
    REQUIRE_THAT(shaded.b(), WithinAbs(0.0, 1e-9));
  }

  SECTION("light behind the surface (dot < 0.0 clamped to 0)") {
    Light light(Vector(0.0, -10.0, 0.0), Colour(1.0, 1.0, 1.0));
    Colour shaded = shader.shade(hit, light);

    REQUIRE_THAT(shaded.r(), WithinAbs(0.0, 1e-9));
    REQUIRE_THAT(shaded.g(), WithinAbs(0.0, 1e-9));
    REQUIRE_THAT(shaded.b(), WithinAbs(0.0, 1e-9));
  }

  SECTION("light at 60 degrees to normal (cos 60 == 0.5)") {
    // Direction vector with y = 0.5, length = 1
    Light light(Vector(std::sqrt(3.0), 1.0, 0.0), Colour(1.0, 1.0, 1.0));
    Colour shaded = shader.shade(hit, light);

    REQUIRE_THAT(shaded.r(), WithinAbs(0.5, 1e-9));
    REQUIRE_THAT(shaded.g(), WithinAbs(0.5, 1e-9));
    REQUIRE_THAT(shaded.b(), WithinAbs(0.0, 1e-9));
  }

  SECTION("takes light colour into account") {
    // Red light on yellow surface gives red reflection
    Light light(Vector(0.0, 10.0, 0.0), Colour(1.0, 0.0, 0.0));
    Colour shaded = shader.shade(hit, light);

    REQUIRE_THAT(shaded.r(), WithinAbs(1.0, 1e-9));
    REQUIRE_THAT(shaded.g(), WithinAbs(0.0, 1e-9));
    REQUIRE_THAT(shaded.b(), WithinAbs(0.0, 1e-9));
  }
}
