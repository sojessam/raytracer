#pragma once

#include "geometry/hit_info.hpp"
#include "math/ray.hpp"

#include <optional>

namespace raytracer {

class Shape {
public:
  virtual ~Shape() = default;

  // Every shape promises: its nearest hit in front of the ray's origin, with t > 0 and a unit normal, or nothing.
  virtual std::optional<Hit> hit(const Ray &ray) const = 0;
};

} // namespace raytracer
