#include "geometry/hit_info.hpp"
#include "material/flat_shader.hpp"
#include "math/vector.hpp"
#include "render/colour.hpp"

#include <catch2/catch_test_macros.hpp>
#include <memory>

using raytracer::Colour;
using raytracer::FlatShader;
using raytracer::HitInfo;
using raytracer::Vector;

TEST_CASE("HitInfo stores t, hit point, surface normal, and material",
          "[geometry]") {
  double t = 4.5;
  Vector point(1.0, 2.0, 3.0);
  Vector normal(0.0, 1.0, 0.0);
  auto material = std::make_shared<FlatShader>(Colour(1.0, 0.0, 0.0));

  HitInfo hit(t, point, normal, material);

  REQUIRE(hit.t == 4.5);

  REQUIRE(hit.point.x() == 1.0);
  REQUIRE(hit.point.y() == 2.0);
  REQUIRE(hit.point.z() == 3.0);

  REQUIRE(hit.normal.x() == 0.0);
  REQUIRE(hit.normal.y() == 1.0);
  REQUIRE(hit.normal.z() == 0.0);

  REQUIRE(hit.material == material);
  REQUIRE(hit.material->shade().r() == 1.0);
}
