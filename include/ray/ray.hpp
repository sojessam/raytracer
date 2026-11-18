#pragma once

#include "math/vector.hpp"

namespace raytracer {

class Ray {
public:
  // Constructors
  Ray();
  Ray(const Vector &origin, const Vector &direction);

  // Accessors
  const Vector &origin() const;
  const Vector &direction() const;

private:
  Vector _origin;
  Vector _direction;
};

} // namespace raytracer
