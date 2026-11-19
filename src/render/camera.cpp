#include "render/camera.hpp"
#include "math/ray.hpp"
#include "math/vector.hpp"
#include "render/colour.hpp"
#include "render/image.hpp"
#include "scene/scene.hpp"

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

Colour Camera::trace(const Ray &ray, const Scene &scene) const {
  auto hitInfo = scene.nearestHit(ray);
  if (hitInfo.has_value() && hitInfo->material) {
    return hitInfo->material->shade(*hitInfo, scene.toLight());
  }
  return Colour(0.0, 0.0, 0.0);
}

void Camera::render(const Scene &scene, Image &image) const {
  const unsigned int width = image.width();
  const unsigned int height = image.height();

  for (unsigned int row = 0; row < height; ++row) {
    for (unsigned int column = 0; column < width; ++column) {
      Ray ray = rayThroughPixel(column, row, width, height);
      image.setPixel(column, row, trace(ray, scene));
    }
  }
}

Image Camera::render(const Scene &scene, unsigned int width,
                     unsigned int height) const {
  Image image(width, height);
  render(scene, image);
  return image;
}

} // namespace raytracer
