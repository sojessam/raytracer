#pragma once

#include "geometry/hit_info.hpp"
#include "geometry/shape.hpp"
#include "geometry/triangle.hpp"
#include "math/ray.hpp"
#include "math/vector.hpp"

#include <cstddef>
#include <optional>
#include <vector>

namespace raytracer {

// A model made of triangles. It is a Shape, so the scene does not need to
// know whether it holds one triangle or a thousand.
class Mesh : public Shape {
public:
  // Constructor
  explicit Mesh(std::vector<Triangle> triangles);

  // Accessors
  std::size_t size() const;

  void translate(const Vector &offset);

  // Ray intersection: the nearest hit among the triangles
  std::optional<Hit> hit(const Ray &ray) const override;

private:
  std::vector<Triangle> _triangles;
  Vector _translation;
};

} // namespace raytracer
