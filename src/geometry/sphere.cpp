#include "geometry/sphere.hpp"
#include <cmath>

namespace raytracer {

Sphere::Sphere(const Vector &center, double radius, const Colour &colour)
    : _center(center), _radius(radius), _colour(colour) {}

const Vector &Sphere::center() const { return _center; }

double Sphere::radius() const { return _radius; }

const Colour &Sphere::colour() const { return _colour; }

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
