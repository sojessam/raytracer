#include "greeter.hpp"

#include <gtest/gtest.h>

TEST(GreeterTest, GreetsDefaultWorld) {
    EXPECT_EQ(raytracer::greet(), "Hello, World! Ready to trace rays.");
}

TEST(GreeterTest, GreetsCustomName) {
    EXPECT_EQ(raytracer::greet("Raytracer Team"), "Hello, Raytracer Team! Ready to trace rays.");
}

TEST(GreeterTest, EmptyNameFallsBackToWorld) {
    EXPECT_EQ(raytracer::greet(""), "Hello, World! Ready to trace rays.");
}

