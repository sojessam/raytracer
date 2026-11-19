#include "geometry/plane.hpp"
#include "geometry/sphere.hpp"
#include "greeter.hpp"
#include "io/png_saver.hpp"
#include "material/lambert_shader.hpp"
#include "math/ray.hpp"
#include "math/vector.hpp"
#include "render/camera.hpp"
#include "render/colour.hpp"
#include "render/image.hpp"
#include "scene/scene.hpp"

#include <iostream>
#include <memory>

int main() {
  using namespace raytracer;

  std::cout << greet("World") << '\n';

  const int imageWidth = 512;
  const int imageHeight = 512;

  Camera camera(Vector(0, 0, -1), 2.0);

  // Sun in the direction (-1, 1, -1); Scene normalises it
  Vector toLight(-1.0, 1.0, -1.0);
  Scene scene(toLight);

  // Yellow sphere
  auto sphereMaterial = std::make_shared<LambertShader>(Colour(1.0, 1.0, 0.0));
  scene.add(std::make_unique<Sphere>(Vector(0, 0, 9), 5, sphereMaterial));

  // Grey floor under the sphere: plane through (0, -5, 0), normal (0, 1, 0), colour (0.8, 0.8, 0.8)
  auto floorMaterial = std::make_shared<LambertShader>(Colour(0.8, 0.8, 0.8));
  scene.add(std::make_unique<Plane>(Vector(0, -5, 0), Vector(0, 1, 0), floorMaterial));

  Image image = camera.render(scene, imageWidth, imageHeight);

  PngSaver saver;
  saver.save(image, "output.png");

  return 0;
}
