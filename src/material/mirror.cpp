#include "material/mirror.hpp"

#include <cmath>
#include <stdexcept>

namespace raytracer {

Mirror::Mirror(double reflectivity) : _reflectivity(reflectivity) {
  if (!std::isfinite(reflectivity) || reflectivity < 0.0 || reflectivity > 1.0) {
    throw std::invalid_argument("Mirror reflectivity must be in [0, 1]");
  }
}

Colour Mirror::shade(const HitInfo &hit, const Vector &toLight) const {
  (void)hit;
  (void)toLight;
  return Colour(0.0, 0.0, 0.0);
}

double Mirror::reflectivity() const { return _reflectivity; }

} // namespace raytracer
