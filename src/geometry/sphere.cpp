#include "geometry/sphere.hpp"
#include "material/flat_shader.hpp"

#include <cmath>
#include <utility>

namespace raytracer {

Sphere::Sphere(const Vector &center, double radius,
               std::shared_ptr<Material> material)
    : _center(center), _radius(radius), _material(std::move(material)) {
  if (!_material) {
    _material = std::make_shared<FlatShader>(Colour(1.0, 0.0, 0.0));
  }
}

const Vector &Sphere::center() const { return _center; }

double Sphere::radius() const { return _radius; }

const Material &Sphere::material() const { return *_material; }

std::shared_ptr<Material> Sphere::materialPtr() const { return _material; }

bool Sphere::hit(const Ray &ray) const {
  Vector O = ray.origin();
  Vector D = ray.direction();
  Vector C = _center;

  Vector L = O - C;

  double a = D.dot(D);
  double b = 2 * L.dot(D);
  double c = L.dot(L) - _radius * _radius;

  double delta = b * b - 4 * a * c;
  if (delta < 0) {
    return false;
  }

  double t1 = (-b - std::sqrt(delta)) / (2 * a);
  double t2 = (-b + std::sqrt(delta)) / (2 * a);

  return t1 > 0 || t2 > 0;
}

} // namespace raytracer
