#include "render/ray_tracer.hpp"
#include "material/material.hpp"
#include "math/ray.hpp"
#include "render/camera.hpp"
#include "scene/scene.hpp"

#include <stdexcept>

namespace raytracer {

namespace {

constexpr double surfaceOffset = 1e-6;

} // namespace

RayTracer::RayTracer(const Colour &background, int reflections)
    : _background(background), _reflections(reflections) {
  if (reflections < 0) {
    throw std::invalid_argument("RayTracer reflections must be non-negative");
  }
}

const Colour &RayTracer::background() const { return _background; }

int RayTracer::reflections() const { return _reflections; }

Colour RayTracer::trace(const Ray &ray, const Scene &scene) const {
  return trace(ray, scene, _reflections);
}

Colour RayTracer::trace(const Ray &ray, const Scene &scene, int bounces) const {
  if (bounces < 0) {
    return Colour();
  }

  auto hit = scene.nearestHit(ray);
  if (!hit) {
    return _background;
  }
  if (!hit->material) {
    return Colour();
  }

  const Material &material = *hit->material;
  const Vector &toLight = scene.toLight();
  const Ray shadowRay(hit->point + hit->normal * surfaceOffset, toLight);
  const bool sunVisible = hit->normal.dot(toLight) > 0.0 &&
                          !scene.occluded(shadowRay);
  const Colour colour = material.shade(
      *hit, DirectionalLighting{toLight, sunVisible, scene.ambient()});
  double reflectivity = material.reflectivity();
  if (reflectivity <= 0.0) {
    return colour;
  }

  // Offset the reflected ray to avoid hitting the same surface immediately.
  Vector direction = ray.direction().normalised().reflected(hit->normal);
  Ray reflected(hit->point + direction * surfaceOffset, direction);
  Colour seen = trace(reflected, scene, bounces - 1);

  return colour * (1.0 - reflectivity) + seen * reflectivity;
}

void RayTracer::render(const Camera &camera, const Scene &scene,
                       Image &image) const {
  const unsigned int width = image.width();
  const unsigned int height = image.height();

  for (unsigned int row = 0; row < height; ++row) {
    for (unsigned int column = 0; column < width; ++column) {
      Ray ray = camera.rayThroughPixel(column, row, width, height);
      image.setPixel(column, row, trace(ray, scene));
    }
  }
}

Image RayTracer::render(const Camera &camera, const Scene &scene,
                        unsigned int width, unsigned int height) const {
  Image image(width, height);
  render(camera, scene, image);
  return image;
}

} // namespace raytracer
