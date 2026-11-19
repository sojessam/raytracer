#include "material/lambert_shader.hpp"
#include "geometry/hit_info.hpp"
#include "render/light.hpp"

#include <algorithm>

namespace raytracer {

LambertShader::LambertShader(const Colour &colour) : _colour(colour) {}

const Colour &LambertShader::colour() const { return _colour; }

Colour LambertShader::shade(const HitInfo &hit, const Vector &toLight) const {
  Vector lightDir = toLight.normalised();
  double dot = hit.normal.dot(lightDir);
  double intensity = std::max(0.0, dot);

  return _colour * intensity;
}

Colour LambertShader::shade(const HitInfo &hit, const Light &light) const {
  Vector toLight = (light.position() - hit.point).normalised();
  return shade(hit, toLight) * light.colour();
}

Colour LambertShader::shade() const { return _colour; }

} // namespace raytracer
