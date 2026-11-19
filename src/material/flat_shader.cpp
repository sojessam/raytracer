#include "material/flat_shader.hpp"

namespace raytracer {

FlatShader::FlatShader(const Colour &colour) : _colour(colour) {}

const Colour &FlatShader::colour() const { return _colour; }

Colour FlatShader::shade(const HitInfo &hit, const Vector &toLight) const {
  (void)hit;
  (void)toLight;
  return _colour;
}

Colour FlatShader::shade(const HitInfo &hit, const Light &light) const {
  (void)hit;
  (void)light;
  return _colour;
}

Colour FlatShader::shade(const Ray &ray) const {
  (void)ray;
  return _colour;
}

Colour FlatShader::shade() const { return _colour; }

} // namespace raytracer
