#pragma once

#include "math/vector.hpp"
#include "math/ray.hpp"

namespace raytracer {

class Camera {
public:
  // Constructors
  Camera();
  explicit Camera(const Vector &position);

  // Accessors
  const Vector &position() const;
  Vector direction() const;

  // Ray generation
  Ray rayThroughCenter() const;

private:
  Vector _position;
};

} // namespace raytracer
