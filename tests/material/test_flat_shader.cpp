#include "material/flat_shader.hpp"
#include "material/material.hpp"
#include "math/ray.hpp"
#include "math/vector.hpp"
#include "render/colour.hpp"

#include <catch2/catch_test_macros.hpp>

using raytracer::Colour;
using raytracer::FlatShader;
using raytracer::Material;
using raytracer::Ray;
using raytracer::Vector;

TEST_CASE("FlatShader stores its colour and returns it via shade()",
          "[material]") {
  Colour red(1.0, 0.0, 0.0);
  FlatShader shader(red);

  REQUIRE(shader.colour().r() == 1.0);
  REQUIRE(shader.colour().g() == 0.0);
  REQUIRE(shader.colour().b() == 0.0);

  Colour shaded = shader.shade();
  REQUIRE(shaded.r() == 1.0);
  REQUIRE(shaded.g() == 0.0);
  REQUIRE(shaded.b() == 0.0);
}

TEST_CASE("FlatShader shade accepts a Ray", "[material]") {
  Colour green(0.0, 1.0, 0.0);
  FlatShader shader(green);
  Ray ray(Vector(0.0, 0.0, -1.0), Vector(0.0, 0.0, 1.0));

  Colour shaded = shader.shade(ray);
  REQUIRE(shaded.r() == 0.0);
  REQUIRE(shaded.g() == 1.0);
  REQUIRE(shaded.b() == 0.0);
}

TEST_CASE("FlatShader can be used through Material base class reference",
          "[material]") {
  Colour blue(0.0, 0.0, 1.0);
  FlatShader shader(blue);
  const Material &material = shader;
  Ray ray(Vector(0.0, 0.0, 0.0), Vector(1.0, 0.0, 0.0));

  Colour shadedWithRay = material.shade(ray);
  REQUIRE(shadedWithRay.r() == 0.0);
  REQUIRE(shadedWithRay.g() == 0.0);
  REQUIRE(shadedWithRay.b() == 1.0);

  Colour shadedNoArg = material.shade();
  REQUIRE(shadedNoArg.r() == 0.0);
  REQUIRE(shadedNoArg.g() == 0.0);
  REQUIRE(shadedNoArg.b() == 1.0);
}

TEST_CASE("FlatShader is not a mirror: its reflectivity is 0", "[material]") {
  FlatShader shader(Colour(1.0, 0.0, 0.0));

  REQUIRE(shader.reflectivity() == 0.0);
}
