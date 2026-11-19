#include "scene/scene.hpp"

#include <utility>

namespace raytracer {

Scene::Scene(const Vector &toLight) : _toLight(toLight.normalised()) {}

const Vector &Scene::toLight() const { return _toLight; }

void Scene::add(std::unique_ptr<Shape> shape) {
  if (shape) {
    _shapes.push_back(std::move(shape));
  }
}

std::optional<Hit> Scene::nearestHit(const Ray &ray) const {
  std::optional<Hit> closestHit = std::nullopt;

  for (const auto &shape : _shapes) {
    auto hit = shape->hit(ray);
    if (hit.has_value()) {
      if (!closestHit.has_value() || hit->t < closestHit->t) {
        closestHit = hit;
      }
    }
  }

  return closestHit;
}

} // namespace raytracer
