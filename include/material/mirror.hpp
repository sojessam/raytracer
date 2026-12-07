#pragma once

#include "material/material.hpp"
#include "render/colour.hpp"

namespace raytracer {

struct HitInfo;
class Vector;

// A black surface that reflects: the camera adds what it sees (see ADR 0009).
class Mirror : public Material {
public:
  // Constructor
  explicit Mirror(double reflectivity = 1.0);

  // Material implementation
  Colour shade(const HitInfo &hit, const Vector &toLight) const override;
  double reflectivity() const override;

private:
  double _reflectivity;
};

} // namespace raytracer
