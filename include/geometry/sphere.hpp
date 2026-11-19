#pragma once

#include "math/ray.hpp"
#include "math/vector.hpp"
#include "render/colour.hpp"

namespace raytracer {

class Sphere {
public:
  // Constructor
  Sphere(const Vector &center, double radius,
         const Colour &colour = Colour(1.0, 0.0, 0.0));

  // Accessors
  const Vector &center() const;
  double radius() const;
  const Colour &colour() const;

  // Ray intersection
  bool hit(const Ray &ray) const;

private:
  Vector _center;
  double _radius;
  Colour _colour;
};

} // namespace raytracer
