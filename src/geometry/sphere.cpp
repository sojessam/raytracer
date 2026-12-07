#include "geometry/sphere.hpp"
#include "material/flat_shader.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>
#include <utility>

namespace raytracer {

Sphere::Sphere(const Vector &center, double radius,
               std::shared_ptr<Material> material)
    : _center(center), _radius(radius), _material(std::move(material)) {
  if (!std::isfinite(radius) || radius <= 0.0) {
    throw std::invalid_argument("Sphere radius must be positive and finite");
  }
  if (!_material) {
    _material = std::make_shared<FlatShader>(Colour(1.0, 0.0, 0.0));
  }
}

const Vector &Sphere::center() const { return _center; }

double Sphere::radius() const { return _radius; }

const Material &Sphere::material() const { return *_material; }

std::shared_ptr<Material> Sphere::materialPtr() const { return _material; }

std::optional<HitInfo> Sphere::hit(const Ray &ray) const {
  Vector O = ray.origin();
  Vector D = ray.direction();
  Vector C = _center;

  Vector L = O - C;

  double a = D.dot(D);
  double b = 2.0 * L.dot(D);
  double c = L.dot(L) - _radius * _radius;

  double delta = b * b - 4.0 * a * c;
  if (delta < 0.0) {
    return std::nullopt;
  }

  double sqrtDelta = std::sqrt(delta);
  double t1 = (-b - sqrtDelta) / (2.0 * a);
  double t2 = (-b + sqrtDelta) / (2.0 * a);

  // Ignore negative t; if both are positive, choose the lowest one
  double t = -1.0;
  if (t1 >= 0.0 && t2 >= 0.0) {
    t = std::min(t1, t2);
  } else if (t1 >= 0.0) {
    t = t1;
  } else if (t2 >= 0.0) {
    t = t2;
  } else {
    return std::nullopt;
  }

  Vector point = ray.at(t);
  Vector normal = (point - _center).normalised();

  return HitInfo(t, point, normal, _material);
}

} // namespace raytracer
