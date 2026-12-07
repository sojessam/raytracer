#pragma once

#include "material/directional_lighting.hpp"
#include "render/colour.hpp"

namespace raytracer {

struct HitInfo;
class Light;
class Ray;

class Material {
public:
  virtual ~Material() = default;

  // Expects unit vectors for the hit normal and the direction toward the sun.
  virtual Colour shade(const HitInfo &hit,
                       const DirectionalLighting &lighting) const = 0;

  // Overload for point lights
  virtual Colour shade(const HitInfo &hit, const Light &light) const {
    (void)hit;
    (void)light;
    return Colour(0.0, 0.0, 0.0);
  }

  // Convenience overloads for parameterless or ray-only contexts
  virtual Colour shade(const Ray &ray) const {
    (void)ray;
    return shade();
  }
  virtual Colour shade() const { return Colour(0.0, 0.0, 0.0); }

  // How much of what the surface reflects is added to its colour: from 0 (not
  // a mirror) to 1 (a perfect mirror). See ADR 0009.
  virtual double reflectivity() const { return 0.0; }
};

} // namespace raytracer
