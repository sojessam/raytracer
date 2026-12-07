#include "geometry/plane.hpp"
#include "geometry/sphere.hpp"
#include "material/flat_shader.hpp"
#include "math/ray.hpp"
#include "math/vector.hpp"
#include "render/colour.hpp"
#include "scene/scene.hpp"

#include <catch2/catch_test_macros.hpp>
#include <catch2/matchers/catch_matchers_floating_point.hpp>
#include <memory>
#include <stdexcept>

using Catch::Matchers::WithinAbs;
using raytracer::Colour;
using raytracer::FlatShader;
using raytracer::Plane;
using raytracer::Ray;
using raytracer::Scene;
using raytracer::Sphere;
using raytracer::Vector;

TEST_CASE("Scene normalises toLight", "[scene]") {
  Scene scene(Vector(0.0, 3.0, -4.0));

  REQUIRE_THAT(scene.toLight().x(), WithinAbs(0.0, 1e-9));
  REQUIRE_THAT(scene.toLight().y(), WithinAbs(0.6, 1e-9));
  REQUIRE_THAT(scene.toLight().z(), WithinAbs(-0.8, 1e-9));
}

TEST_CASE("Scene rejects a light direction without a finite, non-zero length",
          "[scene]") {
  REQUIRE_THROWS_AS(Scene(Vector(0.0, 0.0, 0.0)), std::invalid_argument);
}

TEST_CASE("Scene stores ambient light in the unit interval", "[scene]") {
  const Vector toLight(0, 1, 0);
  REQUIRE(Scene(toLight).ambient() == 0.0);
  REQUIRE(Scene(toLight, 0.2).ambient() == 0.2);
  REQUIRE_THROWS_AS(Scene(toLight, -0.1), std::invalid_argument);
  REQUIRE_THROWS_AS(Scene(toLight, 1.1), std::invalid_argument);
}

TEST_CASE("Scene only counts intersections ahead of the shadow ray",
          "[scene]") {
  Scene scene(Vector(0, 0, 1));
  const Ray ray(Vector(), scene.toLight());
  scene.add(std::make_unique<Sphere>(Vector(0, 0, -2), 1.0));
  REQUIRE_FALSE(scene.occluded(ray));
  scene.add(std::make_unique<Sphere>(Vector(0, 0, 2), 1.0));
  REQUIRE(scene.occluded(ray));
}

TEST_CASE("Scene stores toLight and finds nearest hit among shapes",
          "[scene]") {
  Vector toLight(0.0, 1.0, 0.0);
  Ray ray(Vector(0.0, 0.0, -1.0), Vector(0.0, 0.0, 1.0));

  auto redMaterial = std::make_shared<FlatShader>(Colour(1.0, 0.0, 0.0));
  auto blueMaterial = std::make_shared<FlatShader>(Colour(0.0, 0.0, 1.0));

  SECTION("the sphere, then a blue plane through (0, 0, 2) with normal (0, 0, "
          "-1): the hit is the plane's, at t = 3") {
    Scene scene(toLight);
    REQUIRE(scene.toLight().x() == 0.0);
    REQUIRE(scene.toLight().y() == 1.0);
    REQUIRE(scene.toLight().z() == 0.0);

    scene.add(
        std::make_unique<Sphere>(Vector(0.0, 0.0, 9.0), 5.0, redMaterial));
    scene.add(std::make_unique<Plane>(Vector(0.0, 0.0, 2.0),
                                      Vector(0.0, 0.0, -1.0), blueMaterial));

    auto hitInfo = scene.nearestHit(ray);

    REQUIRE(hitInfo.has_value());
    REQUIRE_THAT(hitInfo->t, WithinAbs(3.0, 1e-9));

    Colour hitColour = hitInfo->material->shade();
    REQUIRE(hitColour.r() == 0.0);
    REQUIRE(hitColour.g() == 0.0);
    REQUIRE(hitColour.b() == 1.0);
  }

  SECTION("the sphere, then a blue plane through (0, 0, 20) with normal (0, 0, "
          "-1): the hit is the sphere's, at t = 5") {
    Scene scene(toLight);
    scene.add(
        std::make_unique<Sphere>(Vector(0.0, 0.0, 9.0), 5.0, redMaterial));
    scene.add(std::make_unique<Plane>(Vector(0.0, 0.0, 20.0),
                                      Vector(0.0, 0.0, -1.0), blueMaterial));

    auto hitInfo = scene.nearestHit(ray);

    REQUIRE(hitInfo.has_value());
    REQUIRE_THAT(hitInfo->t, WithinAbs(5.0, 1e-9));

    Colour hitColour = hitInfo->material->shade();
    REQUIRE(hitColour.r() == 1.0);
    REQUIRE(hitColour.g() == 0.0);
    REQUIRE(hitColour.b() == 0.0);
  }

  SECTION("only a sphere with centre (6, 0, 9): nothing") {
    Scene scene(toLight);
    scene.add(
        std::make_unique<Sphere>(Vector(6.0, 0.0, 9.0), 5.0, redMaterial));

    auto hitInfo = scene.nearestHit(ray);

    REQUIRE_FALSE(hitInfo.has_value());
  }
}
