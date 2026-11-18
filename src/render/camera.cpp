#include "render/camera.hpp"
#include "math/ray.hpp"
#include "math/vector.hpp"

namespace raytracer {

Camera::Camera() : _position(0.0, 0.0, 0.0), _screenWidth(2.0) {}

Camera::Camera(const Vector &position, double screenWidth)
    : _position(position), _screenWidth(screenWidth) {}

const Vector &Camera::position() const { return _position; }

Vector Camera::direction() const { return Vector(0.0, 0.0, 1.0); }

double Camera::screenWidth() const { return _screenWidth; }

Ray Camera::rayThroughCenter() const { return Ray(_position, direction()); }

Ray Camera::rayThroughPixel(int column, int row, int imageWidth,
                            int imageHeight) const {

  double pixelSize = _screenWidth / imageWidth;

  double x = ((column + 0.5) - (imageWidth / 2.0)) * pixelSize;
  double y = -((row + 0.5) - (imageHeight / 2.0)) * pixelSize;

  Vector pixelPosition(x, y, 0);
  Vector direction = pixelPosition - _position;

  return Ray(_position, direction);
}

} // namespace raytracer
