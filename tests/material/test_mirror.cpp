#include "geometry/hit_info.hpp"
#include "material/mirror.hpp"
#include "math/vector.hpp"
#include "render/colour.hpp"

#include <catch2/catch_test_macros.hpp>
#include <limits>
#include <stdexcept>

using raytracer::Colour;
using raytracer::HitInfo;
using raytracer::Mirror;
using raytracer::Vector;

TEST_CASE("Mirror stores its reflectivity", "[material]") {
  Mirror mirror(0.8);

  REQUIRE(mirror.reflectivity() == 0.8);
}

TEST_CASE("Mirror accepts both endpoints of the reflectivity range", "[material]") {
  REQUIRE(Mirror(0.0).reflectivity() == 0.0);
  REQUIRE(Mirror().reflectivity() == 1.0);
}

TEST_CASE("Mirror rejects invalid reflectivity", "[material]") {
  REQUIRE_THROWS_AS(Mirror(-0.1), std::invalid_argument);
  REQUIRE_THROWS_AS(Mirror(1.1), std::invalid_argument);
  REQUIRE_THROWS_AS(Mirror(std::numeric_limits<double>::quiet_NaN()),
                    std::invalid_argument);
  REQUIRE_THROWS_AS(Mirror(std::numeric_limits<double>::infinity()),
                    std::invalid_argument);
}

TEST_CASE("Mirror's own surface is black: all its colour comes from what it "
          "reflects",
          "[material]") {
  Mirror mirror(1.0);
  HitInfo hit(Vector(0.0, 0.0, 0.0), Vector(0.0, 1.0, 0.0), nullptr);

  Colour shaded = mirror.shade(
      hit, raytracer::DirectionalLighting{Vector(0.0, 1.0, 0.0)});

  REQUIRE(shaded.r() == 0.0);
  REQUIRE(shaded.g() == 0.0);
  REQUIRE(shaded.b() == 0.0);
}

TEST_CASE("Mirror keeps the other Material::shade overloads visible",
          "[material]") {
  Mirror mirror;

  Colour shaded = mirror.shade();

  REQUIRE(shaded.r() == 0.0);
  REQUIRE(shaded.g() == 0.0);
  REQUIRE(shaded.b() == 0.0);
}
