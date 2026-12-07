#pragma once

#include "material/material.hpp"
#include "render/colour.hpp"

namespace raytracer {

struct HitInfo;
class Light;
class Vector;

class LambertShader : public Material {
public:
  // Constructor
  explicit LambertShader(const Colour &colour);

  // Accessors
  const Colour &colour() const;

  // Material implementation
  Colour shade(const HitInfo &hit,
               const DirectionalLighting &lighting) const override;
  Colour shade(const HitInfo &hit, const Light &light) const override;
  Colour shade() const override;

private:
  Colour _colour;
};

} // namespace raytracer
