#include "io/jpeg_saver.hpp"
#include "render/image.hpp"

#define STB_IMAGE_WRITE_IMPLEMENTATION
#include "stb_image_write.h"

#include <algorithm>
#include <stdexcept>
#include <string>
#include <vector>

namespace raytracer {

namespace {

constexpr int kQuality = 90; // 1 to 100: good enough for a preview (ADR 0008)
constexpr int kChannels = 3; // RGB: JPEG has no alpha

unsigned char toByte(double value) {
  return static_cast<unsigned char>(std::clamp(value, 0.0, 1.0) * 255.0 + 0.5);
}

} // namespace

void JpegSaver::save(const Image &image, const std::string &filepath) {
  const unsigned int width = image.width();
  const unsigned int height = image.height();

  std::vector<unsigned char> rgb;
  rgb.reserve(static_cast<std::size_t>(width) * height * kChannels);

  for (unsigned int y = 0; y < height; ++y) {
    for (unsigned int x = 0; x < width; ++x) {
      const Colour &c = image.pixel(x, y);
      rgb.push_back(toByte(c.r()));
      rgb.push_back(toByte(c.g()));
      rgb.push_back(toByte(c.b()));
    }
  }

  if (stbi_write_jpg(filepath.c_str(), static_cast<int>(width),
                     static_cast<int>(height), kChannels, rgb.data(),
                     kQuality) == 0) {
    throw std::runtime_error("Failed to save JPEG '" + filepath + "'");
  }
}

} // namespace raytracer
