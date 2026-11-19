#pragma once

#include "material/material.hpp"
#include "math/ray.hpp"
#include "render/colour.hpp"

namespace raytracer {

class FlatShader : public Material {
public:
  // Constructor
  explicit FlatShader(const Colour &colour);

  // Accessors
  const Colour &colour() const;

  // Material implementation
  Colour shade(const Ray &ray) const override;
  Colour shade() const override;

private:
  Colour _colour;
};

} // namespace raytracer
