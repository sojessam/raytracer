#include "material/mirror.hpp"

#include <cmath>
#include <stdexcept>
#include <utility>

namespace raytracer {

Mirror::Mirror(double reflectivity, std::shared_ptr<const Material> surface)
    : _reflectivity(reflectivity), _surface(std::move(surface)) {
  if (!std::isfinite(reflectivity) || reflectivity < 0.0 || reflectivity > 1.0) {
    throw std::invalid_argument("Mirror reflectivity must be in [0, 1]");
  }
}

Colour Mirror::shade(const HitInfo &hit,
                     const DirectionalLighting &lighting) const {
  return _surface ? _surface->shade(hit, lighting) : Colour();
}

Colour Mirror::shade(const HitInfo &hit, const Light &light) const {
  return _surface ? _surface->shade(hit, light) : Colour();
}

Colour Mirror::shade(const Ray &ray) const {
  return _surface ? _surface->shade(ray) : Colour();
}

Colour Mirror::shade() const { return _surface ? _surface->shade() : Colour(); }

double Mirror::reflectivity() const { return _reflectivity; }

} // namespace raytracer
