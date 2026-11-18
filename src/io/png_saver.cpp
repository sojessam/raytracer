#include "io/png_saver.hpp"
#include "render/image.hpp"

#include "lodepng.h"

#include <algorithm>
#include <stdexcept>
#include <string>
#include <vector>

namespace raytracer {

PngSaver::PngSaver(const std::string &defaultFilepath)
    : _filepath(defaultFilepath) {}

const std::string &PngSaver::filepath() const { return _filepath; }

void PngSaver::save(const Image &image, const std::string &filepath) {
  const unsigned int width = image.width();
  const unsigned int height = image.height();

  std::vector<unsigned char> pngBuffer;
  pngBuffer.reserve(static_cast<std::size_t>(width) * height * 4);

  auto toByte = [](double val) -> unsigned char {
    double clamped = std::clamp(val, 0.0, 1.0);
    return static_cast<unsigned char>(clamped * 255.0 + 0.5);
  };

  for (unsigned int y = 0; y < height; ++y) {
    for (unsigned int x = 0; x < width; ++x) {
      const Colour &c = image.pixel(x, y);
      pngBuffer.push_back(toByte(c.r()));
      pngBuffer.push_back(toByte(c.g()));
      pngBuffer.push_back(toByte(c.b()));
      pngBuffer.push_back(255); // Alpha channel: fully opaque
    }
  }

  unsigned int error =
      lodepng::encode(filepath, pngBuffer, width, height, LCT_RGBA, 8);
  if (error != 0) {
    throw std::runtime_error("Failed to save PNG '" + filepath +
                             "': " + lodepng_error_text(error));
  }
}

void PngSaver::save(const Image &image) { save(image, _filepath); }

} // namespace raytracer
