#pragma once

#include "geometry/hit_info.hpp"
#include "geometry/shape.hpp"
#include "material/material.hpp"
#include "math/ray.hpp"
#include "math/vector.hpp"

#include <memory>
#include <optional>

namespace raytracer {

class Plane : public Shape {
public:
  // Constructor
  Plane(const Vector &point, const Vector &normal,
        std::shared_ptr<Material> material);

  // Accessors
  const Vector &point() const;
  const Vector &normal() const;
  const Material &material() const;
  std::shared_ptr<Material> materialPtr() const;

  // Ray intersection
  std::optional<Hit> hit(const Ray &ray) const override;

private:
  Vector _point;
  Vector _normal;
  std::shared_ptr<Material> _material;
};

} // namespace raytracer
