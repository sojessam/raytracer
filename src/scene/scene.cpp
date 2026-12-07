#include "scene/scene.hpp"

#include <cmath>
#include <stdexcept>
#include <utility>

namespace raytracer {

Scene::Scene(const Vector &toLight, double ambient)
    : _toLight(toLight.normalised()), _ambient(ambient) {
  if (!std::isfinite(_toLight.length())) {
    throw std::invalid_argument(
        "Scene light direction must have a finite, non-zero length");
  }
  if (!std::isfinite(ambient) || ambient < 0.0 || ambient > 1.0) {
    throw std::invalid_argument("Scene ambient must be in [0, 1]");
  }
}

const Vector &Scene::toLight() const { return _toLight; }

double Scene::ambient() const { return _ambient; }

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

bool Scene::occluded(const Ray &ray) const {
  for (const auto &shape : _shapes) {
    if (const auto hit = shape->hit(ray); hit && hit->t > 0.0) {
      return true;
    }
  }
  return false;
}

} // namespace raytracer
