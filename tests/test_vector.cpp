#include "vector.hpp"

#include <catch2/catch_test_macros.hpp>

TEST_CASE("Vector addition", "[vector]") {
    raytracer::Vector v1(1.0, 2.0, 3.0);
    raytracer::Vector v2(4.0, 5.0, 6.0);
    raytracer::Vector result = v1.add(v2);

    REQUIRE(result.getX() == 5.0);
    REQUIRE(result.getY() == 7.0);
    REQUIRE(result.getZ() == 9.0);
}

TEST_CASE("Vector subtraction", "[vector]") {
    raytracer::Vector v1(-1.0, 4.0, 0.0);
    raytracer::Vector v2(-5.0, 2.0, 1.0);
    raytracer::Vector result = v1.sub(v2);

    REQUIRE(result.getX() == 4.0);
    REQUIRE(result.getY() == 2.0);
    REQUIRE(result.getZ() == -1.0);
}
