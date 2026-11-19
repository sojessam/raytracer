#pragma once

#include "math/ray.hpp"
#include "render/colour.hpp"

namespace raytracer {

class Material {
public:
  virtual ~Material() = default;

  virtual Colour shade(const Ray &ray) const = 0;
  virtual Colour shade() const = 0;
};

} // namespace raytracer
