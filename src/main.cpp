#include "geometry/sphere.hpp"
#include "greeter.hpp"
#include "math/vector.hpp"
#include "ray/ray.hpp"

#include <iostream>

int main() {
  std::cout << raytracer::greet("World") << '\n';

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

  Ray ray(Vector(0, 0, -1), Vector(0, 0, 1));
  Sphere sphere(Vector(10, 0, 9), 5);

  bool hit = sphere.hit(ray);
  if (hit) {
    std::cout << "Ray hit the sphere\n";
  } else {
    std::cout << "Ray miss the sphere\n";
  }

  return 0;
}
