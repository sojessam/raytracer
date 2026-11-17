#include "math/vector.hpp"

#include <catch2/catch_test_macros.hpp>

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
