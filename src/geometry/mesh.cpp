#include "geometry/mesh.hpp"

#include <utility>

namespace raytracer {

Mesh::Mesh(std::vector<Triangle> triangles)
    : _triangles(std::move(triangles)) {}

std::size_t Mesh::size() const { return _triangles.size(); }

std::optional<Hit> Mesh::hit(const Ray &ray) const {
  std::optional<Hit> nearest;

  for (const auto &triangle : _triangles) {
    auto hit = triangle.hit(ray);
    if (hit && (!nearest || hit->t < nearest->t)) {
      nearest = hit;
    }
  }

  return nearest;
}

} // namespace raytracer
