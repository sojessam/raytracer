#pragma once

#include "math/vector.hpp"

namespace raytracer {

class Ray {
public:
  // Constructor
  Ray(const Vector &origin, const Vector &direction);

  // Accessors
  const Vector &origin() const;
  const Vector &direction() const;

  // Point evaluation along the ray: origin + direction * t
  Vector at(double t) const;

private:
  Vector _origin;
  Vector _direction;
};

} // namespace raytracer
