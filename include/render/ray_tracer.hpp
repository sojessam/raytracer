#pragma once

#include "render/colour.hpp"
#include "render/image.hpp"

namespace raytracer {

class Camera;
class Ray;
class Scene;

class RayTracer {
public:
  explicit RayTracer(const Colour &background = Colour(), int reflections = 5);
  Colour trace(const Ray &ray, const Scene &scene) const;
  Colour trace(const Ray &ray, const Scene &scene, int bounces) const;
  void render(const Camera &camera, const Scene &scene, Image &image) const;
  Image render(const Camera &camera, const Scene &scene, unsigned int width,
               unsigned int height) const;

private:
  Colour _background;
  int _reflections;
};

} // namespace raytracer
