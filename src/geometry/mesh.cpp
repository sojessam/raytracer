#include "geometry/mesh.hpp"

#include <utility>

namespace raytracer {

Mesh::Mesh(std::vector<Triangle> triangles)
    : _triangles(std::move(triangles)) {}

std::size_t Mesh::size() const { return _triangles.size(); }

void Mesh::translate(const Vector &offset) {
  _translation = _translation + offset;
}

std::optional<Hit> Mesh::hit(const Ray &ray) const {
  const Ray localRay(ray.origin() - _translation, ray.direction());
  std::optional<Hit> nearest;

  for (const auto &triangle : _triangles) {
    auto hit = triangle.hit(localRay);
    if (hit && (!nearest || hit->t < nearest->t)) {
      nearest = hit;
    }
  }

  if (nearest) {
    nearest->point = ray.at(nearest->t);
  }
  return nearest;
}

} // namespace raytracer
