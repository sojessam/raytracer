#include "io/jpeg_saver.hpp"
#include "render/colour.hpp"
#include "render/image.hpp"

#define STB_IMAGE_IMPLEMENTATION
#include "stb_image.h"

#include <catch2/catch_test_macros.hpp>
#include <cstdio>
#include <cstdlib>
#include <fstream>
#include <stdexcept>
#include <string>

namespace {

// JPEG is lossy: a decoded byte may be off by a little from the one we saved.
bool near(int actual, int expected) { return std::abs(actual - expected) <= 2; }

raytracer::Image plainImage(const raytracer::Colour &colour) {
  raytracer::Image image(16, 16);
  for (unsigned int y = 0; y < image.height(); ++y) {
    for (unsigned int x = 0; x < image.width(); ++x) {
      image.setPixel(x, y, colour);
    }
  }
  return image;
}

} // namespace

TEST_CASE("JpegSaver writes a file that starts with the JPEG marker FF D8",
          "[io]") {
  const std::string filename = "test_marker.jpg";

  raytracer::JpegSaver saver;
  saver.save(plainImage(raytracer::Colour(1.0, 0.5, 0.0)), filename);

  std::ifstream file(filename, std::ios::binary);
  REQUIRE(file.get() == 0xFF);
  REQUIRE(file.get() == 0xD8);

  file.close();
  std::remove(filename.c_str());
}

TEST_CASE("JpegSaver saves the size and the colours of the image", "[io]") {
  const std::string filename = "test_output.jpg";

  SECTION("colour (1.0, 0.5, 0.0) reads back as bytes (255, 128, 0)") {
    raytracer::JpegSaver saver;
    saver.save(plainImage(raytracer::Colour(1.0, 0.5, 0.0)), filename);

    int width = 0, height = 0, channels = 0;
    unsigned char *pixels = stbi_load(filename.c_str(), &width, &height,
                                      &channels, 3);
    REQUIRE(pixels != nullptr);
    REQUIRE(width == 16);
    REQUIRE(height == 16);
    REQUIRE(near(pixels[0], 255));
    REQUIRE(near(pixels[1], 128));
    REQUIRE(near(pixels[2], 0));
    stbi_image_free(pixels);
  }

  SECTION("colour (2.0, -1.0, 0.5) is clamped to bytes (255, 0, 128)") {
    raytracer::JpegSaver saver;
    saver.save(plainImage(raytracer::Colour(2.0, -1.0, 0.5)), filename);

    int width = 0, height = 0, channels = 0;
    unsigned char *pixels = stbi_load(filename.c_str(), &width, &height,
                                      &channels, 3);
    REQUIRE(pixels != nullptr);
    REQUIRE(near(pixels[0], 255));
    REQUIRE(near(pixels[1], 0));
    REQUIRE(near(pixels[2], 128));
    stbi_image_free(pixels);
  }

  std::remove(filename.c_str());
}

TEST_CASE("JpegSaver throws when the file cannot be written", "[io]") {
  raytracer::JpegSaver saver;
  REQUIRE_THROWS_AS(saver.save(plainImage(raytracer::Colour(0.0, 0.0, 0.0)),
                               "no_such_directory/image.jpg"),
                    std::runtime_error);
}
