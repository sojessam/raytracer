#include "geometry/hit_info.hpp"
#include "geometry/plane.hpp"
#include "material/flat_shader.hpp"
#include "math/ray.hpp"
#include "math/vector.hpp"
#include "render/colour.hpp"

#include <catch2/catch_test_macros.hpp>
#include <catch2/matchers/catch_matchers_floating_point.hpp>
#include <limits>
#include <memory>
#include <stdexcept>

using Catch::Matchers::WithinAbs;
using raytracer::Colour;
using raytracer::FlatShader;
using raytracer::Plane;
using raytracer::Ray;
using raytracer::Vector;

TEST_CASE("Plane intersection with the client's numbers and a green material",
          "[plane]") {
  auto greenMaterial = std::make_shared<FlatShader>(Colour(0.0, 1.0, 0.0));

  SECTION("the floor: point (0, 0, 0), normal (0, 1, 0), and the ray from (0, "
          "8, 0) with direction (3, -4, 0)") {
    Plane floor(Vector(0.0, 0.0, 0.0), Vector(0.0, 1.0, 0.0), greenMaterial);
    Ray ray(Vector(0.0, 8.0, 0.0), Vector(3.0, -4.0, 0.0));

    auto hitInfo = floor.hit(ray);

    REQUIRE(hitInfo.has_value());
    REQUIRE_THAT(hitInfo->t, WithinAbs(2.0, 1e-9));

    REQUIRE_THAT(hitInfo->point.x(), WithinAbs(6.0, 1e-9));
    REQUIRE_THAT(hitInfo->point.y(), WithinAbs(0.0, 1e-9));
    REQUIRE_THAT(hitInfo->point.z(), WithinAbs(0.0, 1e-9));

    REQUIRE_THAT(hitInfo->normal.x(), WithinAbs(0.0, 1e-9));
    REQUIRE_THAT(hitInfo->normal.y(), WithinAbs(1.0, 1e-9));
    REQUIRE_THAT(hitInfo->normal.z(), WithinAbs(0.0, 1e-9));

    REQUIRE(hitInfo->material == greenMaterial);
    REQUIRE(hitInfo->material->shade().r() == 0.0);
    REQUIRE(hitInfo->material->shade().g() == 1.0);
    REQUIRE(hitInfo->material->shade().b() == 0.0);
  }

  SECTION("the line 3x + 4y = 24: point (8, 0, 0), normal (3, 4, 0), and the "
          "ray from (-8, 0, 0) with direction (4, 3, 0)") {
    Plane plane(Vector(8.0, 0.0, 0.0), Vector(3.0, 4.0, 0.0), greenMaterial);
    Ray ray(Vector(-8.0, 0.0, 0.0), Vector(4.0, 3.0, 0.0));

    auto hitInfo = plane.hit(ray);

    REQUIRE(hitInfo.has_value());
    REQUIRE_THAT(hitInfo->t, WithinAbs(2.0, 1e-9));

    REQUIRE_THAT(hitInfo->point.x(), WithinAbs(0.0, 1e-9));
    REQUIRE_THAT(hitInfo->point.y(), WithinAbs(6.0, 1e-9));
    REQUIRE_THAT(hitInfo->point.z(), WithinAbs(0.0, 1e-9));

    REQUIRE_THAT(hitInfo->normal.x(), WithinAbs(0.6, 1e-9));
    REQUIRE_THAT(hitInfo->normal.y(), WithinAbs(0.8, 1e-9));
    REQUIRE_THAT(hitInfo->normal.z(), WithinAbs(0.0, 1e-9));

    REQUIRE(hitInfo->material == greenMaterial);
  }

  SECTION("the floor, with the direction (5, 0, 0): nothing, it's parallel") {
    Plane floor(Vector(0.0, 0.0, 0.0), Vector(0.0, 1.0, 0.0), greenMaterial);
    Ray ray(Vector(0.0, 8.0, 0.0), Vector(5.0, 0.0, 0.0));

    auto hitInfo = floor.hit(ray);

    REQUIRE_FALSE(hitInfo.has_value());
  }

  SECTION("the floor, with the direction (3, 4, 0): nothing, it's behind") {
    Plane floor(Vector(0.0, 0.0, 0.0), Vector(0.0, 1.0, 0.0), greenMaterial);
    Ray ray(Vector(0.0, 8.0, 0.0), Vector(3.0, 4.0, 0.0));

    auto hitInfo = floor.hit(ray);

    REQUIRE_FALSE(hitInfo.has_value());
  }
}

TEST_CASE("Plane rejects a normal without a finite, non-zero length", "[plane]") {
  const auto material = std::make_shared<FlatShader>(Colour(0.0, 1.0, 0.0));
  const double infinity = std::numeric_limits<double>::infinity();

  REQUIRE_THROWS_AS(Plane(Vector(), Vector(0.0, 0.0, 0.0), material),
                    std::invalid_argument);
  REQUIRE_THROWS_AS(Plane(Vector(), Vector(infinity, 0.0, 0.0), material),
                    std::invalid_argument);
}
