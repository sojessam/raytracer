#include "render/camera.hpp"
#include "geometry/sphere.hpp"
#include "math/ray.hpp"
#include "math/vector.hpp"
#include "render/colour.hpp"
#include "render/image.hpp"
#include "render/light.hpp"

namespace raytracer {

Camera::Camera() : _position(0.0, 0.0, 0.0), _screenWidth(2.0) {}

Camera::Camera(const Vector &position, double screenWidth)
    : _position(position), _screenWidth(screenWidth) {}

const Vector &Camera::position() const { return _position; }

Vector Camera::direction() const { return Vector(0.0, 0.0, 1.0); }

double Camera::screenWidth() const { return _screenWidth; }

Ray Camera::rayThroughCenter() const { return Ray(_position, direction()); }

Ray Camera::rayThroughPixel(int column, int row, int imageWidth,
                            int imageHeight) const {

  double pixelSize = _screenWidth / imageWidth;

  double x = ((column + 0.5) - (imageWidth / 2.0)) * pixelSize;
  double y = -((row + 0.5) - (imageHeight / 2.0)) * pixelSize;

  Vector pixelPosition(x, y, 0);
  Vector direction = pixelPosition - _position;

  return Ray(_position, direction);
}

Colour Camera::trace(const Ray &ray, const Sphere &sphere,
                     const Light &light) const {
  auto hitInfo = sphere.hit(ray);
  if (hitInfo.has_value() && hitInfo->material) {
    return hitInfo->material->shade(*hitInfo, light);
  }
  return Colour(0.0, 0.0, 0.0);
}

Colour Camera::trace(const Ray &ray, const Sphere &sphere) const {
  Light defaultLight(_position, Colour(1.0, 1.0, 1.0));
  return trace(ray, sphere, defaultLight);
}

void Camera::render(const Sphere &sphere, const Light &light,
                    Image &image) const {
  const unsigned int width = image.width();
  const unsigned int height = image.height();

  for (unsigned int row = 0; row < height; ++row) {
    for (unsigned int column = 0; column < width; ++column) {
      Ray ray = rayThroughPixel(column, row, width, height);
      image.setPixel(column, row, trace(ray, sphere, light));
    }
  }
}

void Camera::render(const Sphere &sphere, Image &image) const {
  Light defaultLight(_position, Colour(1.0, 1.0, 1.0));
  render(sphere, defaultLight, image);
}

Image Camera::render(const Sphere &sphere, const Light &light,
                     unsigned int width, unsigned int height) const {
  Image image(width, height);
  render(sphere, light, image);
  return image;
}

Image Camera::render(const Sphere &sphere, unsigned int width,
                     unsigned int height) const {
  Light defaultLight(_position, Colour(1.0, 1.0, 1.0));
  return render(sphere, defaultLight, width, height);
}

} // namespace raytracer
