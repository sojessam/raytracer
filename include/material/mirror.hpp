#pragma once

#include "material/material.hpp"
#include "render/colour.hpp"

#include <memory>

namespace raytracer {

struct HitInfo;

// A surface that reflects its surroundings (see ADR 0009 and ADR 0013).
// It delegates its own shade to the wrapped surface; without one it is black.
class Mirror : public Material {
public:
  // Throws std::invalid_argument if reflectivity is outside [0, 1] or non-finite.
  explicit Mirror(double reflectivity = 1.0,
                  std::shared_ptr<const Material> surface = nullptr);

  // Material implementation
  Colour shade(const HitInfo &hit,
               const DirectionalLighting &lighting) const override;
  Colour shade(const HitInfo &hit, const Light &light) const override;
  Colour shade(const Ray &ray) const override;
  Colour shade() const override;
  double reflectivity() const override;

private:
  double _reflectivity;
  std::shared_ptr<const Material> _surface;
};

} // namespace raytracer
