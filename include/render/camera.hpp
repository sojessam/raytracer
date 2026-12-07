#pragma once

#include "math/ray.hpp"
#include "math/vector.hpp"
#include "render/colour.hpp"
#include "render/image.hpp"

namespace raytracer {

class Scene;

class Camera {
public:
  // Constructors
  Camera();
  explicit Camera(const Vector &position, double screenWidth = 2.0);

  // Accessors
  const Vector &position() const;
  Vector direction() const;
  double screenWidth() const;

  // Ray generation
  Ray rayThroughCenter() const;
  Ray rayThroughPixel(int column, int row, int imageWidth,
                      int imageHeight) const;

  // Ray tracing: follows the reflected ray on mirrors, up to `bounces` times
  Colour trace(const Ray &ray, const Scene &scene, int bounces = 5) const;

  // Rendering
  void render(const Scene &scene, Image &image) const;
  Image render(const Scene &scene, unsigned int width,
               unsigned int height) const;

private:
  Vector _position;
  double _screenWidth;
};

} // namespace raytracer
