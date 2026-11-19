#pragma once

#include "render/colour.hpp"

namespace raytracer {

struct HitInfo;
class Light;
class Ray;

class Material {
public:
  virtual ~Material() = default;

  // Primary shading method with HitInfo and Light
  virtual Colour shade(const HitInfo &hit, const Light &light) const = 0;

  // Convenience overloads for parameterless or ray-only contexts
  virtual Colour shade() const { return Colour(0.0, 0.0, 0.0); }
  virtual Colour shade(const Ray &ray) const {
    (void)ray;
    return shade();
  }
};

} // namespace raytracer
