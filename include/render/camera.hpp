#pragma once

#include "math/ray.hpp"
#include "math/vector.hpp"

namespace raytracer {

class Camera {
public:
  // Constructors
  Camera();
  explicit Camera(const Vector &position, double screenWidth = 2.0);
  Camera(const Vector &position, const Vector &screenCentre, double screenWidth);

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
  Vector _screenCentre;
  Vector _direction;
  Vector _right;
  Vector _up;
  double _screenWidth;
};

} // namespace raytracer
