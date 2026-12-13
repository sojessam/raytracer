#include "render/camera.hpp"

#include <cmath>
#include <stdexcept>

namespace raytracer {

Camera::Camera() : Camera(Vector()) {}

Camera::Camera(const Vector &position, double screenWidth)
    : Camera(position, position + Vector(0, 0, 1), screenWidth) {}

Camera::Camera(const Vector &position, const Vector &screenCentre,
               double screenWidth)
    : _position(position), _screenCentre(screenCentre), _screenWidth(screenWidth) {
  const Vector view = _screenCentre - _position;
  const double distance = view.length();
  if (!std::isfinite(distance) || distance <= 0.0) {
    throw std::invalid_argument("Camera screenCentre must differ from the eye");
  }
  if (!std::isfinite(screenWidth) || screenWidth <= 0.0) {
    throw std::invalid_argument("Camera screenWidth must be positive and finite");
  }

  // The screen is level: "level" has no meaning looking straight up or down.
  if (view.x() == 0.0 && view.z() == 0.0) {
    throw std::invalid_argument("Camera cannot look straight up or down");
  }

  _direction = view * (1.0 / distance);
  _right = Vector(0, 1, 0).cross(_direction).normalised();
  _up = _direction.cross(_right);
}

const Vector &Camera::position() const { return _position; }

Vector Camera::direction() const { return _direction; }

double Camera::screenWidth() const { return _screenWidth; }

Ray Camera::rayThroughCenter() const {
  return Ray(_position, _screenCentre - _position);
}

Ray Camera::rayThroughPixel(int column, int row, int imageWidth,
                            int imageHeight) const {

  double pixelSize = _screenWidth / imageWidth;

  double x = ((column + 0.5) - (imageWidth / 2.0)) * pixelSize;
  double y = -((row + 0.5) - (imageHeight / 2.0)) * pixelSize;

  // Through the pixel's centre, with a unit direction (RFC 02, 2.5).
  const Vector toPixel = (_screenCentre - _position) + _right * x + _up * y;
  return Ray(_position, toPixel.normalised());
}

} // namespace raytracer
