#pragma once

#include "math/vector.hpp"
#include "ray/ray.hpp"

namespace raytracer {

class Sphere {
public:
  // Constructors
  Sphere();
  Sphere(const Vector &center, double radius);

  // Accessors
  const Vector &center() const;
  double radius() const;

  // Ray intersection
  bool hit(const Ray &ray) const;

private:
  Vector _center;
  double _radius;
};

} // namespace raytracer
