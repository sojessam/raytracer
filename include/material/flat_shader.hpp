#pragma once

#include "material/material.hpp"
#include "render/colour.hpp"

namespace raytracer {

struct HitInfo;
class Light;
class Ray;
class Vector;

class FlatShader : public Material {
public:
  // Constructor
  explicit FlatShader(const Colour &colour);

  // Accessors
  const Colour &colour() const;

  // Material implementation
  Colour shade(const HitInfo &hit,
               const DirectionalLighting &lighting) const override;
  Colour shade(const HitInfo &hit, const Light &light) const override;
  Colour shade(const Ray &ray) const override;
  Colour shade() const override;

private:
  Colour _colour;
};

} // namespace raytracer
