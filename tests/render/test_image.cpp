#include "render/colour.hpp"
#include "render/image.hpp"

#include <catch2/catch_test_macros.hpp>

TEST_CASE("Image dimensions", "[image]") {
  raytracer::Image image(10, 20);

  REQUIRE(image.width() == 10);
  REQUIRE(image.height() == 20);
}

TEST_CASE("Image setPixel sets specific pixel while others remain black", "[image]") {
  const unsigned int width = 5;
  const unsigned int height = 4;
  raytracer::Image image(width, height);

  raytracer::Colour red(1.0, 0.0, 0.0);
  image.setPixel(3, 2, red);

  for (unsigned int y = 0; y < height; ++y) {
    for (unsigned int x = 0; x < width; ++x) {
      const raytracer::Colour &c = image.pixel(x, y);
      if (x == 3 && y == 2) {
        REQUIRE(c.r() == 1.0);
        REQUIRE(c.g() == 0.0);
        REQUIRE(c.b() == 0.0);
      } else {
        REQUIRE(c.r() == 0.0);
        REQUIRE(c.g() == 0.0);
        REQUIRE(c.b() == 0.0);
      }
    }
  }
}
