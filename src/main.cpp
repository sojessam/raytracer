#include "greeter.hpp"
#include "vector.hpp"

#include <iostream>

int main() {
  std::cout << raytracer::greet("World") << '\n';

  using raytracer::Vector;

  Vector v1(1, 2, 3);
  Vector v2(4, 5, 6);
  Vector v3 = v1.add(v2);
  Vector v4 = v1.sub(v2);

  std::cout << "v3 (add): (" << v3.getX() << ", " << v3.getY() << ", " << v3.getZ() << ")\n";
  std::cout << "v4 (sub): (" << v4.getX() << ", " << v4.getY() << ", " << v4.getZ() << ")\n";

  return 0;
}
