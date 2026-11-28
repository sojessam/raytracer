#include "geometry/triangle.hpp"
#include "material/flat_shader.hpp"

#include <cmath>
#include <utility>

namespace raytracer {

Triangle::Triangle(const Vector &a, const Vector &b, const Vector &c,
                   std::shared_ptr<Material> material)
    : _a(a), _edge1(b - a), _edge2(c - a),
      _normal(_edge1.cross(_edge2).normalised()),
      _material(std::move(material)) {
  if (!_material) {
    _material = std::make_shared<FlatShader>(Colour(1.0, 0.0, 0.0));
  }
}

const Material &Triangle::material() const { return *_material; }

std::shared_ptr<Material> Triangle::materialPtr() const { return _material; }

// Solves O + tD = A + u(B - A) + v(C - A) for t, u, v.
// The point is inside the triangle when u >= 0, v >= 0 and u + v <= 1.
std::optional<Hit> Triangle::hit(const Ray &ray) const {
  Vector p = ray.direction().cross(_edge2);
  double det = _edge1.dot(p);
  if (std::abs(det) < 1e-9) {
    return std::nullopt; // the ray is parallel to the triangle
  }

  Vector s = ray.origin() - _a;
  double u = s.dot(p) / det;
  if (u < 0.0 || u > 1.0) {
    return std::nullopt;
  }

  Vector q = s.cross(_edge1);
  double v = ray.direction().dot(q) / det;
  if (v < 0.0 || u + v > 1.0) {
    return std::nullopt;
  }

  double t = _edge2.dot(q) / det;
  if (t <= 0.0) {
    return std::nullopt;
  }

  return Hit(t, ray.at(t), _normal, _material);
}

} // namespace raytracer
