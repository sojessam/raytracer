#pragma once

#include "render/image.hpp"

#include <string>

namespace raytracer {

class ImageSaver {
public:
  virtual ~ImageSaver() = default;

  virtual void save(const Image &image, const std::string &filepath) = 0;
};

} // namespace raytracer
