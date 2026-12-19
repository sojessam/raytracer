#include "io/png_saver.hpp"
#include "render/image.hpp"

#include "lodepng.h"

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
  pngBuffer.reserve(static_cast<std::size_t>(width) * height * 3);

  for (unsigned int y = 0; y < height; ++y) {
    for (unsigned int x = 0; x < width; ++x) {
      const Colour &c = image.pixel(x, y);
      pngBuffer.push_back(toByte(c.r()));
      pngBuffer.push_back(toByte(c.g()));
      pngBuffer.push_back(toByte(c.b()));
    }
  }

  // Always 8-bit RGB, without alpha (RFC 06): by default lodepng would pick a
  // palette or fewer bits when the image has few colours.
  lodepng::State state;
  state.encoder.auto_convert = 0;
  state.info_raw.colortype = LCT_RGB;
  state.info_png.color.colortype = LCT_RGB;
  std::vector<unsigned char> png;
  unsigned int error = lodepng::encode(png, pngBuffer, width, height, state);
  if (error == 0) {
    error = lodepng::save_file(png, filepath);
  }
  if (error != 0) {
    throw std::runtime_error("Failed to save PNG '" + filepath +
                             "': " + lodepng_error_text(error));
  }
}

void PngSaver::save(const Image &image) { save(image, _filepath); }

} // namespace raytracer
