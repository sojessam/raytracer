#include "material/lambert_shader.hpp"
#include "geometry/hit_info.hpp"
#include "render/light.hpp"

#include <algorithm>

namespace raytracer {

LambertShader::LambertShader(const Colour &colour) : _colour(colour) {}

const Colour &LambertShader::colour() const { return _colour; }

Colour LambertShader::shade(const HitInfo &hit,
                            const DirectionalLighting &lighting) const {
  const double diffuse = lighting.sunVisible
                             ? std::max(0.0, hit.normal.dot(lighting.toLight))
                             : 0.0;
  // RFC 02: colour x (ambient + N.L), not clamped until the pixel's byte.
  return _colour * (lighting.ambient + diffuse);
}

Colour LambertShader::shade(const HitInfo &hit, const Light &light) const {
  Vector toLight = (light.position() - hit.point).normalised();
  return shade(hit, DirectionalLighting{toLight}) * light.colour();
}

Colour LambertShader::shade() const { return _colour; }

} // namespace raytracer
