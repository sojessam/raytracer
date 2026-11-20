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

TEST_CASE("PngSaver default filepath is image.png", "[io]") {
  raytracer::PngSaver saver;
  REQUIRE(saver.filepath() == "image.png");
}
