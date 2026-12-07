#include "material/mirror.hpp"

namespace raytracer {

Mirror::Mirror(double reflectivity) : _reflectivity(reflectivity) {}

Colour Mirror::shade(const HitInfo &hit, const Vector &toLight) const {
  (void)hit;
  (void)toLight;
  return Colour(0.0, 0.0, 0.0);
}

double Mirror::reflectivity() const { return _reflectivity; }

} // namespace raytracer
