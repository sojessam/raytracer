#include "render/camera.hpp"
#include "math/vector.hpp"
#include "math/ray.hpp"

namespace raytracer {

Camera::Camera() : _position(0.0, 0.0, 0.0) {}

Camera::Camera(const Vector &position) : _position(position) {}

const Vector &Camera::position() const { return _position; }

Vector Camera::direction() const { return Vector(0.0, 0.0, 1.0); }

Ray Camera::rayThroughCenter() const {
  return Ray(_position, direction());
}

} // namespace raytracer
