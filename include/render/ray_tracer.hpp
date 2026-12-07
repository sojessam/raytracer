#pragma once

#include "render/colour.hpp"
#include "render/image.hpp"

namespace raytracer {

class Camera;
class Ray;
class Scene;

class RayTracer {
public:
  Colour trace(const Ray &ray, const Scene &scene, int bounces = 5) const;
  void render(const Camera &camera, const Scene &scene, Image &image) const;
  Image render(const Camera &camera, const Scene &scene, unsigned int width,
               unsigned int height) const;
};

} // namespace raytracer
