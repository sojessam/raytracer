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

TEST_CASE("LambertShader adds ambient and N.L, as RFC 02 and RFC 07's "
          "shadow scene do",
          "[material]") {
  using raytracer::DirectionalLighting;
  // The floor of conformance/shadow: grey 0.5, N = (0, 1, 0),
  // L = (-1, 1.5, -0.8) / sqrt(3.89), so N.L = 0.7605, and ambient 0.1.
  LambertShader grey(Colour(0.5, 0.5, 0.5));
  HitInfo floor(Vector(0.0, 0.0, 0.0), Vector(0.0, 1.0, 0.0), nullptr);
  const Vector toSun = Vector(-1.0, 1.5, -0.8).normalised();
  const double nDotL = 1.5 / std::sqrt(3.89);

  SECTION("a lit point gets colour x (ambient + N.L)") {
    Colour lit = grey.shade(floor, DirectionalLighting{toSun, true, 0.1});

    REQUIRE_THAT(lit.r(), WithinAbs(0.5 * (0.1 + nDotL), 1e-12));
    REQUIRE_THAT(lit.g(), WithinAbs(0.5 * (0.1 + nDotL), 1e-12));
    REQUIRE_THAT(lit.b(), WithinAbs(0.5 * (0.1 + nDotL), 1e-12));
    // 255 x 0.4303 = 109.7: the check pixel (20, 170) is (109, 109, 109).
    REQUIRE(static_cast<int>(255.0 * lit.r()) == 109);
  }

  SECTION("a point in shadow gets colour x ambient") {
    Colour shadowed =
        grey.shade(floor, DirectionalLighting{toSun, false, 0.1});

    REQUIRE_THAT(shadowed.r(), WithinAbs(0.05, 1e-12));
    REQUIRE(static_cast<int>(255.0 * shadowed.r()) == 12);
  }

  SECTION("the sum is not clamped: clamping happens once, on the pixel") {
    LambertShader white(Colour(1.0, 1.0, 1.0));
    Colour bright = white.shade(
        floor, DirectionalLighting{Vector(0.0, 1.0, 0.0), true, 0.5});

    REQUIRE_THAT(bright.r(), WithinAbs(1.5, 1e-12));
  }
}
