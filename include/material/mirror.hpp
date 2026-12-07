#pragma once

#include "material/material.hpp"
#include "render/colour.hpp"

namespace raytracer {

struct HitInfo;
class Vector;

// A black surface that reflects its surroundings (see ADR 0009).
class Mirror : public Material {
public:
  // Throws std::invalid_argument if reflectivity is outside [0, 1] or non-finite.
  explicit Mirror(double reflectivity = 1.0);

  // Material implementation
  using Material::shade;
  Colour shade(const HitInfo &hit, const Vector &toLight) const override;
  double reflectivity() const override;

private:
  double _reflectivity;
};

} // namespace raytracer
