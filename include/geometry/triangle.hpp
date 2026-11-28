#pragma once

#include "geometry/hit_info.hpp"
#include "geometry/shape.hpp"
#include "material/material.hpp"
#include "math/ray.hpp"
#include "math/vector.hpp"

#include <memory>
#include <optional>

namespace raytracer {

// The normal is (b - a) x (c - a), so the order of the corners decides which
// side it faces. Swap two corners to turn it over.
class Triangle : public Shape {
public:
  // Constructor
  Triangle(const Vector &a, const Vector &b, const Vector &c,
           std::shared_ptr<Material> material = nullptr);

  // Accessors
  const Material &material() const;
  std::shared_ptr<Material> materialPtr() const;

  // Ray intersection (Moller-Trumbore)
  std::optional<Hit> hit(const Ray &ray) const override;

private:
  Vector _a;
  Vector _edge1;
  Vector _edge2;
  Vector _normal;
  std::shared_ptr<Material> _material;
};

} // namespace raytracer
