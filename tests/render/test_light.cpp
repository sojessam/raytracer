#include "math/vector.hpp"
#include "render/colour.hpp"
#include "render/light.hpp"

#include <catch2/catch_test_macros.hpp>

using raytracer::Colour;
using raytracer::Light;
using raytracer::Vector;

TEST_CASE("Light stores its position and colour", "[light]") {
  Vector position(1.0, 2.0, 3.0);
  Colour colour(1.0, 0.5, 0.2);
  Light light(position, colour);

  REQUIRE(light.position().x() == 1.0);
  REQUIRE(light.position().y() == 2.0);
  REQUIRE(light.position().z() == 3.0);

  REQUIRE(light.colour().r() == 1.0);
  REQUIRE(light.colour().g() == 0.5);
  REQUIRE(light.colour().b() == 0.2);
}
