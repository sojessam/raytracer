#include "material/lambert_shader.hpp"
#include "geometry/hit_info.hpp"
#include "render/light.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace raytracer {

LambertShader::LambertShader(const Colour &colour, double reflectivity)
    : _colour(colour), _reflectivity(reflectivity) {
  if (!std::isfinite(reflectivity) || reflectivity < 0.0 || reflectivity > 1.0) {
    throw std::invalid_argument("Lambert reflectivity must be in [0, 1]");
  }
}

const Colour &LambertShader::colour() const { return _colour; }

Colour LambertShader::shade(const HitInfo &hit,
                            const DirectionalLighting &lighting) const {
  const double diffuse = lighting.sunVisible
                             ? std::max(0.0, hit.normal.dot(lighting.toLight))
                             : 0.0;
  return _colour * (lighting.ambient + (1.0 - lighting.ambient) * diffuse);
}

Colour LambertShader::shade(const HitInfo &hit, const Light &light) const {
  Vector toLight = (light.position() - hit.point).normalised();
  return shade(hit, DirectionalLighting{toLight}) * light.colour();
}

Colour LambertShader::shade() const { return _colour; }

double LambertShader::reflectivity() const { return _reflectivity; }

} // namespace raytracer
