#pragma once

#include "geometry/hit_info.hpp"
#include "material/material.hpp"
#include "math/ray.hpp"
#include "math/vector.hpp"

#include <memory>
#include <optional>

namespace raytracer {

class Sphere {
public:
  // Constructor
  Sphere(const Vector &center, double radius,
         std::shared_ptr<Material> material = nullptr);

  // Accessors
  const Vector &center() const;
  double radius() const;
  const Material &material() const;
  std::shared_ptr<Material> materialPtr() const;

  // Ray intersection
  std::optional<HitInfo> hit(const Ray &ray) const;

private:
  Vector _center;
  double _radius;
  std::shared_ptr<Material> _material;
};

} // namespace raytracer
