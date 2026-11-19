#pragma once

#include "math/ray.hpp"
#include "math/vector.hpp"
#include "render/colour.hpp"

namespace raytracer {

class Image;
class Light;
class Sphere;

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

  // Ray tracing
  Colour trace(const Ray &ray, const Sphere &sphere, const Light &light) const;
  Colour trace(const Ray &ray, const Sphere &sphere) const;

  // Rendering
  void render(const Sphere &sphere, const Light &light, Image &image) const;
  void render(const Sphere &sphere, Image &image) const;
  Image render(const Sphere &sphere, const Light &light, unsigned int width,
               unsigned int height) const;
  Image render(const Sphere &sphere, unsigned int width,
               unsigned int height) const;

private:
  Vector _position;
  double _screenWidth;
};

} // namespace raytracer
