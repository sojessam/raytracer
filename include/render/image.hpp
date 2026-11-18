#pragma once

#include "render/colour.hpp"

#include <vector>

namespace raytracer {

class Image {
public:
  // Constructor
  Image(unsigned int width, unsigned int height);

  // Accessors
  unsigned int width() const;
  unsigned int height() const;

  // Pixel operations
  void setPixel(unsigned int x, unsigned int y, const Colour &colour);
  const Colour &pixel(unsigned int x, unsigned int y) const;

private:
  unsigned int _width;
  unsigned int _height;
  std::vector<Colour> _pixels;
};

} // namespace raytracer
