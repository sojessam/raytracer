#pragma once

#include "io/image_saver.hpp"

#include <string>

namespace raytracer {

class JpegSaver : public ImageSaver {
public:
  // ImageSaver implementation
  void save(const Image &image, const std::string &filepath) override;
};

} // namespace raytracer
