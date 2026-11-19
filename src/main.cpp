#include "geometry/sphere.hpp"
#include "greeter.hpp"
#include "io/png_saver.hpp"
#include "material/lambert_shader.hpp"
#include "math/ray.hpp"
#include "math/vector.hpp"
#include "render/camera.hpp"
#include "render/colour.hpp"
#include "render/image.hpp"
#include "render/light.hpp"

#include <iostream>
#include <memory>

int main() {
  using namespace raytracer;

  std::cout << greet("World") << '\n';

  const int imageWidth = 512;
  const int imageHeight = 512;

  Camera camera(Vector(0, 0, -1), 2.0);

  // Sphere avec LambertShader jaune
  auto material = std::make_shared<LambertShader>(Colour(1.0, 1.0, 0.0));
  Sphere sphere(Vector(0, 0, 9), 5, material);

  // Light in front of and above-left of the sphere
  Light light(Vector(-5.0, 5.0, 0.0), Colour(1.0, 1.0, 1.0));

  Image image = camera.render(sphere, light, imageWidth, imageHeight);

  PngSaver saver;
  saver.save(image, "output.png");

  return 0;
}
