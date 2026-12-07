#pragma once

#include "math/ray.hpp"
#include "math/vector.hpp"

namespace raytracer {

class Camera {
public:
  // Constructors
  Camera();
  explicit Camera(const Vector &position, double screenWidth = 2.0);

  // Accessors
  const Vector &position() const;
  Vector direction() const;
  double screenWidth() const;

  // Ray generation
  Ray rayThroughCenter() const;
  Ray rayThroughPixel(int column, int row, int imageWidth,
                      int imageHeight) const;

private:
  Vector _position;
  double _screenWidth;
};

} // namespace raytracer
