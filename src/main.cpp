#include "geometry/sphere.hpp"
#include "greeter.hpp"
#include "io/png_saver.hpp"
#include "material/flat_shader.hpp"
#include "math/ray.hpp"
#include "math/vector.hpp"
#include "render/camera.hpp"
#include "render/colour.hpp"
#include "render/image.hpp"

#include <iostream>
#include <memory>

int main() {
  using namespace raytracer;

  std::cout << greet("World") << '\n';

  const int imageWidth = 512;
  const int imageHeight = 512;

  Camera camera(Vector(0, 0, -1), 2.0);

  // Sphere avec FlatShader rouge
  auto material = std::make_shared<FlatShader>(Colour(1.0, 1.0, 0.0));
  Sphere sphere(Vector(0, 0, 9), 5, material);

  Image image = camera.render(sphere, imageWidth, imageHeight);

  PngSaver saver;
  saver.save(image, "output.png");

  return 0;
}
