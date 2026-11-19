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

TEST_CASE("Ray at(t) computes points along the ray", "[ray]") {
  raytracer::Ray ray(raytracer::Vector(1.0, 2.0, 3.0),
                     raytracer::Vector(2.0, 3.0, 4.0));

  SECTION("at(0) returns the ray origin") {
    raytracer::Vector p = ray.at(0.0);
    REQUIRE(p.x() == 1.0);
    REQUIRE(p.y() == 2.0);
    REQUIRE(p.z() == 3.0);
  }

  SECTION("at(1.0) returns origin + direction") {
    raytracer::Vector p = ray.at(1.0);
    REQUIRE(p.x() == 3.0);
    REQUIRE(p.y() == 5.0);
    REQUIRE(p.z() == 7.0);
  }

  SECTION("at(2.5) scales direction by 2.5") {
    raytracer::Vector p = ray.at(2.5);
    REQUIRE(p.x() == 6.0);
    REQUIRE(p.y() == 9.5);
    REQUIRE(p.z() == 13.0);
  }
}
