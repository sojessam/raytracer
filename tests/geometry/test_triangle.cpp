#include "geometry/triangle.hpp"
#include "material/flat_shader.hpp"
#include "math/ray.hpp"
#include "math/vector.hpp"
#include "render/colour.hpp"

#include <catch2/catch_test_macros.hpp>
#include <catch2/matchers/catch_matchers_floating_point.hpp>
#include <memory>

using Catch::Matchers::WithinAbs;
using raytracer::Colour;
using raytracer::FlatShader;
using raytracer::Ray;
using raytracer::Triangle;
using raytracer::Vector;

// The triangle A(0, 0, 0), B(4, 0, 0), C(0, 4, 0) lies in the plane z = 0.
// Its normal is (B - A) x (C - A) = (4, 0, 0) x (0, 4, 0) = (0, 0, 16),
// so the unit normal is (0, 0, 1). A point (x, y, 0) is inside when
// x >= 0, y >= 0 and x + y <= 4.
TEST_CASE("Triangle intersection with A(0, 0, 0), B(4, 0, 0), C(0, 4, 0)",
          "[triangle]") {
  auto greenMaterial = std::make_shared<FlatShader>(Colour(0.0, 1.0, 0.0));
  Triangle triangle(Vector(0.0, 0.0, 0.0), Vector(4.0, 0.0, 0.0),
                    Vector(0.0, 4.0, 0.0), greenMaterial);

  SECTION("the ray from (1, 1, -5) with direction (0, 0, 1): hit at t = 5, "
          "point (1, 1, 0), normal (0, 0, 1)") {
    auto hit = triangle.hit(Ray(Vector(1.0, 1.0, -5.0), Vector(0.0, 0.0, 1.0)));

    REQUIRE(hit.has_value());
    REQUIRE_THAT(hit->t, WithinAbs(5.0, 1e-9));

    REQUIRE_THAT(hit->point.x(), WithinAbs(1.0, 1e-9));
    REQUIRE_THAT(hit->point.y(), WithinAbs(1.0, 1e-9));
    REQUIRE_THAT(hit->point.z(), WithinAbs(0.0, 1e-9));

    REQUIRE_THAT(hit->normal.x(), WithinAbs(0.0, 1e-9));
    REQUIRE_THAT(hit->normal.y(), WithinAbs(0.0, 1e-9));
    REQUIRE_THAT(hit->normal.z(), WithinAbs(1.0, 1e-9));

    REQUIRE(hit->material == greenMaterial);
  }

  SECTION("the ray from (0, 0, -4) with direction (1, 1, 4): hit at t = 1, "
          "point (1, 1, 0)") {
    auto hit = triangle.hit(Ray(Vector(0.0, 0.0, -4.0), Vector(1.0, 1.0, 4.0)));

    REQUIRE(hit.has_value());
    REQUIRE_THAT(hit->t, WithinAbs(1.0, 1e-9));
    REQUIRE_THAT(hit->point.x(), WithinAbs(1.0, 1e-9));
    REQUIRE_THAT(hit->point.y(), WithinAbs(1.0, 1e-9));
    REQUIRE_THAT(hit->point.z(), WithinAbs(0.0, 1e-9));
  }

  SECTION("the ray through (3, 3, 0): nothing, 3 + 3 > 4 is past edge BC") {
    auto hit = triangle.hit(Ray(Vector(3.0, 3.0, -5.0), Vector(0.0, 0.0, 1.0)));
    REQUIRE_FALSE(hit.has_value());
  }

  SECTION("the ray through (-1, 1, 0): nothing, x < 0 is past edge AC") {
    auto hit =
        triangle.hit(Ray(Vector(-1.0, 1.0, -5.0), Vector(0.0, 0.0, 1.0)));
    REQUIRE_FALSE(hit.has_value());
  }

  SECTION("the ray through (1, -1, 0): nothing, y < 0 is past edge AB") {
    auto hit =
        triangle.hit(Ray(Vector(1.0, -1.0, -5.0), Vector(0.0, 0.0, 1.0)));
    REQUIRE_FALSE(hit.has_value());
  }

  SECTION("the direction (1, 0, 0): nothing, it's parallel") {
    auto hit = triangle.hit(Ray(Vector(1.0, 1.0, -5.0), Vector(1.0, 0.0, 0.0)));
    REQUIRE_FALSE(hit.has_value());
  }

  SECTION("the ray from (1, 1, 5) with direction (0, 0, 1): nothing, it's "
          "behind") {
    auto hit = triangle.hit(Ray(Vector(1.0, 1.0, 5.0), Vector(0.0, 0.0, 1.0)));
    REQUIRE_FALSE(hit.has_value());
  }
}

TEST_CASE("Triangle normal follows the order of the corners", "[triangle]") {
  auto greenMaterial = std::make_shared<FlatShader>(Colour(0.0, 1.0, 0.0));

  SECTION("A, C, B gives (0, 4, 0) x (4, 0, 0) = (0, 0, -16): the normal "
          "(0, 0, -1)") {
    Triangle triangle(Vector(0.0, 0.0, 0.0), Vector(0.0, 4.0, 0.0),
                      Vector(4.0, 0.0, 0.0), greenMaterial);

    auto hit = triangle.hit(Ray(Vector(1.0, 1.0, -5.0), Vector(0.0, 0.0, 1.0)));

    REQUIRE(hit.has_value());
    REQUIRE_THAT(hit->normal.x(), WithinAbs(0.0, 1e-9));
    REQUIRE_THAT(hit->normal.y(), WithinAbs(0.0, 1e-9));
    REQUIRE_THAT(hit->normal.z(), WithinAbs(-1.0, 1e-9));
  }
}

TEST_CASE("Triangle without a material is red, like Sphere", "[triangle]") {
  Triangle triangle(Vector(0.0, 0.0, 0.0), Vector(4.0, 0.0, 0.0),
                    Vector(0.0, 4.0, 0.0));

  auto hit = triangle.hit(Ray(Vector(1.0, 1.0, -5.0), Vector(0.0, 0.0, 1.0)));

  REQUIRE(hit.has_value());
  REQUIRE(hit->material != nullptr);
  REQUIRE(hit->material->shade().r() == 1.0);
  REQUIRE(hit->material->shade().g() == 0.0);
  REQUIRE(hit->material->shade().b() == 0.0);
}

TEST_CASE("Triangle gives back its material", "[triangle]") {
  auto greenMaterial = std::make_shared<FlatShader>(Colour(0.0, 1.0, 0.0));
  Triangle triangle(Vector(0.0, 0.0, 0.0), Vector(4.0, 0.0, 0.0),
                    Vector(0.0, 4.0, 0.0), greenMaterial);

  REQUIRE(triangle.materialPtr() == greenMaterial);
  REQUIRE(triangle.material().shade().r() == 0.0);
  REQUIRE(triangle.material().shade().g() == 1.0);
  REQUIRE(triangle.material().shade().b() == 0.0);
}
