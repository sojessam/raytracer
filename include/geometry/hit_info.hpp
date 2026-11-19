#pragma once

#include "material/material.hpp"
#include "math/vector.hpp"

#include <memory>

namespace raytracer {

struct HitInfo {
  double t = 0.0;
  Vector point;
  Vector normal;
  std::shared_ptr<Material> material;

  HitInfo() = default;
  HitInfo(const Vector &hitPoint, const Vector &surfaceNormal,
          std::shared_ptr<Material> hitMaterial, double hitT = 0.0)
      : t(hitT), point(hitPoint), normal(surfaceNormal),
        material(std::move(hitMaterial)) {}
  HitInfo(double hitT, const Vector &hitPoint, const Vector &surfaceNormal,
          std::shared_ptr<Material> hitMaterial)
      : t(hitT), point(hitPoint), normal(surfaceNormal),
        material(std::move(hitMaterial)) {}
};

using Hit = HitInfo;

} // namespace raytracer
