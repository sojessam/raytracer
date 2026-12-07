#include "geometry/plane.hpp"

#include <cmath>
#include <stdexcept>
#include <utility>

namespace raytracer {

Plane::Plane(const Vector &point, const Vector &normal,
             std::shared_ptr<Material> material)
    : _point(point), _normal(normal.normalised()),
      _material(std::move(material)) {
  if (!std::isfinite(_normal.length())) {
    throw std::invalid_argument("Plane normal must have a finite, non-zero length");
  }
}

const Vector &Plane::point() const { return _point; }

const Vector &Plane::normal() const { return _normal; }

const Material &Plane::material() const { return *_material; }

std::shared_ptr<Material> Plane::materialPtr() const { return _material; }

std::optional<Hit> Plane::hit(const Ray &ray) const {
  double denom = _normal.dot(ray.direction());
  if (std::abs(denom) < 1e-9) {
    return std::nullopt;
  }

  double t = _normal.dot(_point - ray.origin()) / denom;
  if (t <= 0.0) {
    return std::nullopt;
  }

  Vector hitPoint = ray.at(t);
  return Hit(t, hitPoint, _normal, _material);
}

} // namespace raytracer
