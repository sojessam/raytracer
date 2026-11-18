#include "geometry/sphere.hpp"
#include "greeter.hpp"
#include "io/png_saver.hpp"
#include "math/ray.hpp"
#include "math/vector.hpp"
#include "render/camera.hpp"
#include "render/colour.hpp"
#include "render/image.hpp"

#include <iostream>

int main() {
  using namespace raytracer;

  std::cout << greet("World") << '\n';

  const int imageWidth = 512;
  const int imageHeight = 512;

  Camera camera(Vector(0, 0, -1), 2.0);

  // Sphere, centre et rayon
  Sphere sphere(Vector(0, 0, 9), 5);

  Image image(imageWidth, imageHeight);

  for (int row = 0; row < imageHeight; ++row) {
    for (int column = 0; column < imageWidth; ++column) {
      Ray ray = camera.rayThroughPixel(column, row, imageWidth, imageHeight);

      Colour colour(0, 0, 0);
      bool hit = sphere.hit(ray);
      if (hit) {
        colour = Colour(1, 0, 0);
      }

      image.setPixel(column, row, colour);
    }
  }

  PngSaver saver = PngSaver();
  saver.save(image, "output.png");

  return 0;
}
