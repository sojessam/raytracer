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
  std::cout << raytracer::greet("World") << '\n';

  using raytracer::Camera;
  using raytracer::Colour;
  using raytracer::Image;
  using raytracer::PngSaver;
  using raytracer::Ray;
  using raytracer::Sphere;
  using raytracer::Vector;

  Vector v1(1, 2, 3);
  Vector v2(4, 5, 6);
  Vector v3 = v1 + v2;
  Vector v4 = v1 - v2;
  Vector v5 = v1 * 2.0;
  Vector v6 = v1 * v2;

  std::cout << "v3 (add): (" << v3.x() << ", " << v3.y() << ", " << v3.z()
            << ")\n";
  std::cout << "v4 (sub): (" << v4.x() << ", " << v4.y() << ", " << v4.z()
            << ")\n";
  std::cout << "v5 (scale * 2): (" << v5.x() << ", " << v5.y() << ", " << v5.z()
            << ")\n";
  std::cout << "v6 (component mult): (" << v6.x() << ", " << v6.y() << ", "
            << v6.z() << ")\n";

  Camera camera(Vector(0, 0, -1));
  Ray ray = camera.rayThroughCenter();
  Sphere sphere(Vector(0, 0, 9), 5);

  Colour colour(0.0, 0.0, 0.0);
  bool hit = sphere.hit(ray);
  if (hit) {
    colour = Colour(1, 0, 0);
  }

  std::cout << colour.r() << " " << colour.g() << " " << colour.b() << '\n';

  Image image(800, 600);
  image.setPixel(400, 300, colour);
  std::cout << "Image pixel (400, 300): " << image.pixel(400, 300).r() << ' '
            << image.pixel(400, 300).g() << ' '
            << image.pixel(400, 300).b() << '\n';

  PngSaver saver;
  saver.save(image, "output.png");
  std::cout << "Saved image to output.png\n";

  return 0;
}
