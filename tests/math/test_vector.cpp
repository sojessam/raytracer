#include "math/vector.hpp"
#include <catch2/catch_test_macros.hpp>
#include <catch2/matchers/catch_matchers_floating_point.hpp>

TEST_CASE("Vector addition", "[vector]") {
  raytracer::Vector v1(1.0, 2.0, 3.0);
  raytracer::Vector v2(4.0, 5.0, 6.0);
  raytracer::Vector result = v1 + v2;

  REQUIRE(result.x() == 5.0);
  REQUIRE(result.y() == 7.0);
  REQUIRE(result.z() == 9.0);
}

TEST_CASE("Vector subtraction", "[vector]") {
  raytracer::Vector v1(-1.0, 4.0, 0.0);
  raytracer::Vector v2(-5.0, 2.0, 1.0);
  raytracer::Vector result = v1 - v2;

  REQUIRE(result.x() == 4.0);
  REQUIRE(result.y() == 2.0);
  REQUIRE(result.z() == -1.0);
}

TEST_CASE("Vector multiplication by scalar", "[vector]") {
  raytracer::Vector v(1.0, -2.0, 3.0);

  SECTION("vector * scalar") {
    raytracer::Vector result = v * 2.5;
    REQUIRE(result.x() == 2.5);
    REQUIRE(result.y() == -5.0);
    REQUIRE(result.z() == 7.5);
  }

  SECTION("scalar * vector (commutative)") {
    raytracer::Vector result = 2.5 * v;
    REQUIRE(result.x() == 2.5);
    REQUIRE(result.y() == -5.0);
    REQUIRE(result.z() == 7.5);
  }
}

TEST_CASE("Vector multiplication by vector", "[vector]") {
  raytracer::Vector v1(1.0, 2.0, 3.0);
  raytracer::Vector v2(4.0, 5.0, 6.0);
  raytracer::Vector result = v1 * v2;

  REQUIRE(result.x() == 4.0);
  REQUIRE(result.y() == 10.0);
  REQUIRE(result.z() == 18.0);
}

TEST_CASE("Ray equation O + t * D", "[vector]") {
  raytracer::Vector O(0.0, 8.0, 0.0);
  raytracer::Vector D(3.0, -4.0, 0.0);
  double t = 2.0;

  raytracer::Vector result = O + t * D;

  REQUIRE(result.x() == 6.0);
  REQUIRE(result.y() == 0.0);
  REQUIRE(result.z() == 0.0);
}

TEST_CASE("Vector dot product", "[vector]") {
  SECTION("(3, 4, 0).dot((4, 3, 0)) is 24") {
    raytracer::Vector v1(3.0, 4.0, 0.0);
    raytracer::Vector v2(4.0, 3.0, 0.0);
    REQUIRE(v1.dot(v2) == 24.0);
  }

  SECTION("(3, 4, 0).dot((4, -3, 0)) is 0") {
    raytracer::Vector v1(3.0, 4.0, 0.0);
    raytracer::Vector v2(4.0, -3.0, 0.0);
    REQUIRE(v1.dot(v2) == 0.0);
  }

  SECTION("(3, 4, 12).dot((4, 3, 1)) is 36") {
    raytracer::Vector v1(3.0, 4.0, 12.0);
    raytracer::Vector v2(4.0, 3.0, 1.0);
    REQUIRE(v1.dot(v2) == 36.0);
  }
}

TEST_CASE("Vector length", "[vector]") {
  SECTION("(3, -4, 0).length() is 5") {
    raytracer::Vector v(3.0, -4.0, 0.0);
    REQUIRE(v.length() == 5.0);
  }

  SECTION("(3, 4, 12).length() is 13") {
    raytracer::Vector v(3.0, 4.0, 12.0);
    REQUIRE(v.length() == 13.0);
  }
}

TEST_CASE("Vector normalisation", "[vector]") {
  using Catch::Matchers::WithinAbs;

  SECTION("(3, 4, 0).normalised() gives (3/5, 4/5, 0)") {
    raytracer::Vector v(3.0, 4.0, 0.0);
    raytracer::Vector result = v.normalised();

    REQUIRE_THAT(result.x(), WithinAbs(3.0 / 5.0, 1e-9));
    REQUIRE_THAT(result.y(), WithinAbs(4.0 / 5.0, 1e-9));
    REQUIRE_THAT(result.z(), WithinAbs(0.0, 1e-9));
    REQUIRE_THAT(result.length(), WithinAbs(1.0, 1e-9));
  }

  SECTION("(3, -4, 0).normalised() gives (0.6, -0.8, 0)") {
    raytracer::Vector v(3.0, -4.0, 0.0);
    raytracer::Vector result = v.normalised();

    REQUIRE_THAT(result.x(), WithinAbs(0.6, 1e-9));
    REQUIRE_THAT(result.y(), WithinAbs(-0.8, 1e-9));
    REQUIRE_THAT(result.z(), WithinAbs(0.0, 1e-9));
  }

  SECTION("(3, 4, 12).normalised().length() is 1") {
    raytracer::Vector v(3.0, 4.0, 12.0);
    REQUIRE_THAT(v.normalised().length(), WithinAbs(1.0, 1e-9));
  }
}

TEST_CASE("Vector cross product", "[vector]") {
  SECTION("(1, 0, 0).cross((0, 1, 0)) is (0, 0, 1)") {
    raytracer::Vector result =
        raytracer::Vector(1.0, 0.0, 0.0).cross(raytracer::Vector(0.0, 1.0, 0.0));
    REQUIRE(result.x() == 0.0);
    REQUIRE(result.y() == 0.0);
    REQUIRE(result.z() == 1.0);
  }

  SECTION("(1, 2, 3).cross((4, 5, 6)) is (-3, 6, -3)") {
    raytracer::Vector result =
        raytracer::Vector(1.0, 2.0, 3.0).cross(raytracer::Vector(4.0, 5.0, 6.0));
    REQUIRE(result.x() == -3.0);
    REQUIRE(result.y() == 6.0);
    REQUIRE(result.z() == -3.0);
  }

  SECTION("(4, 5, 6).cross((1, 2, 3)) is (3, -6, 3): the order matters") {
    raytracer::Vector result =
        raytracer::Vector(4.0, 5.0, 6.0).cross(raytracer::Vector(1.0, 2.0, 3.0));
    REQUIRE(result.x() == 3.0);
    REQUIRE(result.y() == -6.0);
    REQUIRE(result.z() == 3.0);
  }
}

TEST_CASE("Vector reflected about a unit normal", "[vector]") {
  raytracer::Vector up(0.0, 1.0, 0.0);

  SECTION("(1, -1, 0) bounces off a floor as (1, 1, 0)") {
    raytracer::Vector result = raytracer::Vector(1.0, -1.0, 0.0).reflected(up);
    REQUIRE(result.x() == 1.0);
    REQUIRE(result.y() == 1.0);
    REQUIRE(result.z() == 0.0);
  }

  SECTION("(0, -1, 0) straight down comes straight back up") {
    raytracer::Vector result = raytracer::Vector(0.0, -1.0, 0.0).reflected(up);
    REQUIRE(result.x() == 0.0);
    REQUIRE(result.y() == 1.0);
    REQUIRE(result.z() == 0.0);
  }

  SECTION("(1, 0, 0) along the floor does not change") {
    raytracer::Vector result = raytracer::Vector(1.0, 0.0, 0.0).reflected(up);
    REQUIRE(result.x() == 1.0);
    REQUIRE(result.y() == 0.0);
    REQUIRE(result.z() == 0.0);
  }
}
