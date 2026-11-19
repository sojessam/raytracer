#pragma once

#include "math/vector.hpp"
#include "render/colour.hpp"

namespace raytracer {

class Light {
public:
  // Constructor
  Light(const Vector &position, const Colour &colour);

  // Accessors
  const Vector &position() const;
  const Colour &colour() const;

private:
  Vector _position;
  Colour _colour;
};

} // namespace raytracer
