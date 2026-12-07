#include "geometry/hit_info.hpp"
#include "material/mirror.hpp"
#include "math/vector.hpp"
#include "render/colour.hpp"

#include <catch2/catch_test_macros.hpp>

using raytracer::Colour;
using raytracer::HitInfo;
using raytracer::Mirror;
using raytracer::Vector;

TEST_CASE("Mirror stores its reflectivity", "[material]") {
  Mirror mirror(0.8);

  REQUIRE(mirror.reflectivity() == 0.8);
}

TEST_CASE("Mirror's own surface is black: all its colour comes from what it "
          "reflects",
          "[material]") {
  Mirror mirror(1.0);
  HitInfo hit(Vector(0.0, 0.0, 0.0), Vector(0.0, 1.0, 0.0), nullptr);

  Colour shaded = mirror.shade(hit, Vector(0.0, 1.0, 0.0));

  REQUIRE(shaded.r() == 0.0);
  REQUIRE(shaded.g() == 0.0);
  REQUIRE(shaded.b() == 0.0);
}
