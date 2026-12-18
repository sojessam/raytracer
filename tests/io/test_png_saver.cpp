#include "io/png_saver.hpp"
#include "render/colour.hpp"
#include "render/image.hpp"

#include "lodepng.h"

#include <catch2/catch_test_macros.hpp>
#include <cstdio>
#include <vector>

TEST_CASE("PngSaver saves an image to a valid PNG file", "[io]") {
  const unsigned int width = 2;
  const unsigned int height = 2;
  raytracer::Image image(width, height);

  image.setPixel(0, 0, raytracer::Colour(1.0, 0.0, 0.0));
  image.setPixel(1, 0, raytracer::Colour(0.0, 1.0, 0.0));
  image.setPixel(0, 1, raytracer::Colour(0.0, 0.0, 1.0));
  image.setPixel(1, 1, raytracer::Colour(1.0, 1.0, 1.0));

  const std::string filename = "test_output.png";

  raytracer::PngSaver saver;
  saver.save(image, filename);

  std::vector<unsigned char> decodedPixels;
  unsigned int decodedWidth = 0;
  unsigned int decodedHeight = 0;
  unsigned int error =
      lodepng::decode(decodedPixels, decodedWidth, decodedHeight, filename);

  REQUIRE(error == 0);
  REQUIRE(decodedWidth == 2);
  REQUIRE(decodedHeight == 2);

  // Check (0, 0) is red
  REQUIRE(decodedPixels[0] == 255);
  REQUIRE(decodedPixels[1] == 0);
  REQUIRE(decodedPixels[2] == 0);
  REQUIRE(decodedPixels[3] == 255);

  // Check (1, 0) is green
  REQUIRE(decodedPixels[4] == 0);
  REQUIRE(decodedPixels[5] == 255);
  REQUIRE(decodedPixels[6] == 0);
  REQUIRE(decodedPixels[7] == 255);

  std::remove(filename.c_str());
}

TEST_CASE("PngSaver writes 8-bit RGB, even with one colour", "[io]") {
  raytracer::Image image(3, 2);
  for (unsigned int y = 0; y < 2; ++y) {
    for (unsigned int x = 0; x < 3; ++x) {
      image.setPixel(x, y, raytracer::Colour(0.5, 0.25, 0.75));
    }
  }
  const std::string filename = "test_one_colour.png";

  raytracer::PngSaver().save(image, filename);

  std::vector<unsigned char> png;
  REQUIRE(lodepng::load_file(png, filename) == 0);
  lodepng::State state;
  unsigned int width = 0;
  unsigned int height = 0;
  REQUIRE(lodepng_inspect(&width, &height, &state, png.data(), png.size()) == 0);
  REQUIRE(state.info_png.color.colortype == LCT_RGB);
  REQUIRE(state.info_png.color.bitdepth == 8);
  std::remove(filename.c_str());
}

TEST_CASE("PngSaver default filepath is image.png", "[io]") {
  raytracer::PngSaver saver;
  REQUIRE(saver.filepath() == "image.png");
}
