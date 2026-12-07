#include "geometry/mesh.hpp"
#include "geometry/plane.hpp"
#include "geometry/sphere.hpp"
#include "geometry/triangle.hpp"
#include "greeter.hpp"
#include "io/jpeg_saver.hpp"
#include "io/obj_loader.hpp"
#include "material/lambert_shader.hpp"
#include "material/mirror.hpp"
#include "math/vector.hpp"
#include "render/camera.hpp"
#include "render/colour.hpp"
#include "render/image.hpp"
#include "render/ray_tracer.hpp"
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

  // Red triangle in front of the sphere, with its 3 corners inside the frame.
  // Its normal is (B - A) x (C - A) = (2, 7, 0) x (5, 0, 0) = (0, 0, -35):
  // towards the camera
  auto triangleMaterial = std::make_shared<LambertShader>(Colour(1.0, 0.2, 0.2));
  scene.add(std::make_unique<Triangle>(Vector(-4, -4, 4), Vector(-2, 3, 4),
                                       Vector(1, -4, 4), triangleMaterial));

  // Mirror sphere on the right, resting on the floor: it shows the yellow
  // sphere, the floor and the triangle
  auto mirrorMaterial = std::make_shared<Mirror>(0.9);
  scene.add(std::make_unique<Sphere>(Vector(5, -3, 4), 2, mirrorMaterial));

  // Blue pyramid on the right, read from an OBJ file. Run from the project root.
  auto pyramidMaterial = std::make_shared<LambertShader>(Colour(0.2, 0.4, 1.0));
  scene.add(std::make_unique<Mesh>(
      ObjLoader().load("assets/models/pyramid.obj", pyramidMaterial)));

  RayTracer tracer;
  Image image = tracer.render(camera, scene, imageWidth, imageHeight);

  JpegSaver saver;
  saver.save(image, "image.jpg");

  return 0;
}
