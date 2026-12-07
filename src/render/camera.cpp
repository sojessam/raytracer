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

Colour Camera::trace(const Ray &ray, const Scene &scene, int bounces) const {
  if (bounces < 0) {
    return Colour(0.0, 0.0, 0.0);
  }

  auto hitInfo = scene.nearestHit(ray);
  if (!hitInfo.has_value() || !hitInfo->material) {
    return Colour(0.0, 0.0, 0.0);
  }

  const Material &material = *hitInfo->material;
  Colour colour = material.shade(*hitInfo, scene.toLight());
  double reflectivity = material.reflectivity();
  if (reflectivity <= 0.0) {
    return colour;
  }

  // Start a tiny step away, so the reflected ray does not hit the mirror again
  Vector direction = ray.direction().normalised().reflected(hitInfo->normal);
  Ray reflected(hitInfo->point + direction * 1e-6, direction);
  Colour seen = trace(reflected, scene, bounces - 1);

  return colour * (1.0 - reflectivity) + seen * reflectivity;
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
