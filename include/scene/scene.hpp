#pragma once

#include "geometry/hit_info.hpp"
#include "geometry/shape.hpp"
#include "math/ray.hpp"
#include "math/vector.hpp"

#include <memory>
#include <optional>
#include <vector>

namespace raytracer {

class Scene {
public:
  // Constructor
  explicit Scene(const Vector &toLight);

  // Accessors
  const Vector &toLight() const;

  // Shape management
  void add(std::unique_ptr<Shape> shape);

  // Intersection
  std::optional<Hit> nearestHit(const Ray &ray) const;

private:
  Vector _toLight;
  std::vector<std::unique_ptr<Shape>> _shapes;
};

} // namespace raytracer
