#include "math/ray.hpp"

namespace raytracer {

Ray::Ray(const Vector &origin, const Vector &direction)
    : _origin(origin), _direction(direction) {}

const Vector &Ray::origin() const { return _origin; }

const Vector &Ray::direction() const { return _direction; }

Vector Ray::at(double t) const { return _origin + _direction * t; }

} // namespace raytracer
