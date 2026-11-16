#include "greeter.hpp"

#include <catch2/catch_test_macros.hpp>

TEST_CASE("Greeter returns expected greeting messages", "[greeter]") {
    SECTION("Greets default World") {
        REQUIRE(raytracer::greet() == "Hello, World! Ready to trace rays.");
    }

    SECTION("Greets custom name") {
        REQUIRE(raytracer::greet("Raytracer Team") == "Hello, Raytracer Team! Ready to trace rays.");
    }

    SECTION("Empty name falls back to World") {
        REQUIRE(raytracer::greet("") == "Hello, World! Ready to trace rays.");
    }
}
