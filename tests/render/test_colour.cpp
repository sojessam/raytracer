#include "render/colour.hpp"

#include <catch2/catch_test_macros.hpp>

TEST_CASE("Colour defaults to black", "[colour]") {
  raytracer::Colour colour;

  REQUIRE(colour.r() == 0.0);
  REQUIRE(colour.g() == 0.0);
  REQUIRE(colour.b() == 0.0);
}

TEST_CASE("Colour stores its r, g and b components", "[colour]") {
  raytracer::Colour colour(1.0, 0.5, 0.25);

  REQUIRE(colour.r() == 1.0);
  REQUIRE(colour.g() == 0.5);
  REQUIRE(colour.b() == 0.25);
}
