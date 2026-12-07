#pragma once

#include "math/vector.hpp"

namespace raytracer {

struct DirectionalLighting {
  Vector toLight;
  bool sunVisible = true;
  double ambient = 0.0;
};

} // namespace raytracer
