#include "render/colour.hpp"

#include <catch2/catch_test_macros.hpp>
#include <catch2/matchers/catch_matchers_floating_point.hpp>

using Catch::Matchers::WithinAbs;
using raytracer::Colour;

TEST_CASE("Colour defaults to black", "[colour]") {
  Colour colour;

  REQUIRE(colour.r() == 0.0);
  REQUIRE(colour.g() == 0.0);
  REQUIRE(colour.b() == 0.0);
}

TEST_CASE("Colour stores its r, g and b components", "[colour]") {
  Colour colour(1.0, 0.5, 0.25);

  REQUIRE(colour.r() == 1.0);
  REQUIRE(colour.g() == 0.5);
  REQUIRE(colour.b() == 0.25);
}

TEST_CASE("Colour scalar multiplication", "[colour]") {
  Colour colour(1.0, 0.5, 0.2);
  Colour scaled = colour * 0.5;

  REQUIRE_THAT(scaled.r(), WithinAbs(0.5, 1e-9));
  REQUIRE_THAT(scaled.g(), WithinAbs(0.25, 1e-9));
  REQUIRE_THAT(scaled.b(), WithinAbs(0.1, 1e-9));

  Colour commutative = 0.5 * colour;
  REQUIRE_THAT(commutative.r(), WithinAbs(0.5, 1e-9));
  REQUIRE_THAT(commutative.g(), WithinAbs(0.25, 1e-9));
  REQUIRE_THAT(commutative.b(), WithinAbs(0.1, 1e-9));
}

TEST_CASE("Colour component-wise multiplication", "[colour]") {
  Colour c1(1.0, 0.5, 0.2);
  Colour c2(0.5, 2.0, 0.1);
  Colour result = c1 * c2;

  REQUIRE_THAT(result.r(), WithinAbs(0.5, 1e-9));
  REQUIRE_THAT(result.g(), WithinAbs(1.0, 1e-9));
  REQUIRE_THAT(result.b(), WithinAbs(0.02, 1e-9));
}

TEST_CASE("Colour addition", "[colour]") {
  Colour c1(0.25, 0.5, 0.0);
  Colour c2(0.5, 0.25, 1.0);
  Colour result = c1 + c2;

  REQUIRE_THAT(result.r(), WithinAbs(0.75, 1e-9));
  REQUIRE_THAT(result.g(), WithinAbs(0.75, 1e-9));
  REQUIRE_THAT(result.b(), WithinAbs(1.0, 1e-9));
}
