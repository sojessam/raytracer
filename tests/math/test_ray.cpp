#include "math/ray.hpp"
#include "math/vector.hpp"

#include <catch2/catch_test_macros.hpp>

TEST_CASE("Ray stores its origin and direction", "[ray]") {
  raytracer::Ray ray(raytracer::Vector(1.0, 2.0, 3.0),
                     raytracer::Vector(0.0, 1.0, 0.0));

  REQUIRE(ray.origin().x() == 1.0);
  REQUIRE(ray.origin().y() == 2.0);
  REQUIRE(ray.origin().z() == 3.0);
  REQUIRE(ray.direction().x() == 0.0);
  REQUIRE(ray.direction().y() == 1.0);
  REQUIRE(ray.direction().z() == 0.0);
}
