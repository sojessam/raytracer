#include "geometry/mesh.hpp"
#include "geometry/triangle.hpp"
#include "material/flat_shader.hpp"
#include "math/ray.hpp"
#include "math/vector.hpp"
#include "render/colour.hpp"

#include <catch2/catch_test_macros.hpp>
#include <catch2/matchers/catch_matchers_floating_point.hpp>
#include <memory>
#include <vector>

using Catch::Matchers::WithinAbs;
using raytracer::Colour;
using raytracer::FlatShader;
using raytracer::Mesh;
using raytracer::Ray;
using raytracer::Triangle;
using raytracer::Vector;

namespace {

// The triangle A(0, 0, z), B(4, 0, z), C(0, 4, z): a point (x, y, z) is
// inside when x >= 0, y >= 0 and x + y <= 4.
Triangle triangleAt(double z, std::shared_ptr<FlatShader> material) {
  return Triangle(Vector(0.0, 0.0, z), Vector(4.0, 0.0, z),
                  Vector(0.0, 4.0, z), std::move(material));
}

} // namespace

TEST_CASE("Mesh without triangles is never hit", "[mesh]") {
  Mesh mesh({});

  REQUIRE(mesh.size() == 0);
  REQUIRE_FALSE(
      mesh.hit(Ray(Vector(1.0, 1.0, -5.0), Vector(0.0, 0.0, 1.0))).has_value());
}

TEST_CASE("Mesh with triangles at z = 2 and z = 0", "[mesh]") {
  auto far = std::make_shared<FlatShader>(Colour(0.0, 0.0, 1.0));
  auto near = std::make_shared<FlatShader>(Colour(0.0, 1.0, 0.0));
  // The far triangle comes first, so the mesh must compare the hits.
  Mesh mesh({triangleAt(2.0, far), triangleAt(0.0, near)});

  REQUIRE(mesh.size() == 2);

  SECTION("the ray from (1, 1, -5) with direction (0, 0, 1): the nearest "
          "hit, at t = 5 on the triangle at z = 0") {
    auto hit = mesh.hit(Ray(Vector(1.0, 1.0, -5.0), Vector(0.0, 0.0, 1.0)));

    REQUIRE(hit.has_value());
    REQUIRE_THAT(hit->t, WithinAbs(5.0, 1e-9));
    REQUIRE(hit->material == near);
  }

  SECTION("the ray through (3, 3, 0): nothing, it misses both") {
    auto hit = mesh.hit(Ray(Vector(3.0, 3.0, -5.0), Vector(0.0, 0.0, 1.0)));
    REQUIRE_FALSE(hit.has_value());
  }
}

TEST_CASE("Mesh translates hit points and preserves ray parameters and normals",
          "[mesh]") {
  auto material = std::make_shared<FlatShader>(Colour(0, 1, 0));
  Mesh mesh({triangleAt(0, material)});
  mesh.translate(Vector(6, 2, 3));

  const Ray ray(Vector(7, 3, -5), Vector(0, 0, 2));
  const auto hit = mesh.hit(ray);
  REQUIRE(hit.has_value());
  REQUIRE(hit->t == 4.0);
  REQUIRE(hit->point.x() == 7.0);
  REQUIRE(hit->point.y() == 3.0);
  REQUIRE(hit->point.z() == 3.0);
  REQUIRE(hit->normal.z() == 1.0);
  REQUIRE(hit->material == material);

  REQUIRE_FALSE(mesh.hit(Ray(Vector(1, 1, -5), ray.direction())).has_value());
}
