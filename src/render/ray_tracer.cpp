#include "render/ray_tracer.hpp"
#include "material/material.hpp"
#include "math/ray.hpp"
#include "render/camera.hpp"
#include "scene/scene.hpp"

namespace raytracer {

Colour RayTracer::trace(const Ray &ray, const Scene &scene, int bounces) const {
  if (bounces < 0) {
    return Colour();
  }

  auto hit = scene.nearestHit(ray);
  if (!hit || !hit->material) {
    return Colour();
  }

  const Material &material = *hit->material;
  Colour colour = material.shade(*hit, scene.toLight());
  double reflectivity = material.reflectivity();
  if (reflectivity <= 0.0) {
    return colour;
  }

  // Offset the reflected ray to avoid hitting the same surface immediately.
  constexpr double reflectionOffset = 1e-6;
  Vector direction = ray.direction().normalised().reflected(hit->normal);
  Ray reflected(hit->point + direction * reflectionOffset, direction);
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
