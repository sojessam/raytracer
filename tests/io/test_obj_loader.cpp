#include "io/obj_loader.hpp"
#include "material/flat_shader.hpp"
#include "math/ray.hpp"
#include "math/vector.hpp"
#include "render/colour.hpp"

#include <catch2/catch_test_macros.hpp>
#include <catch2/matchers/catch_matchers_floating_point.hpp>
#include <cstdio>
#include <fstream>
#include <memory>
#include <sstream>
#include <stdexcept>
#include <string>

using Catch::Matchers::WithinAbs;
using raytracer::Colour;
using raytracer::FlatShader;
using raytracer::ObjLoader;
using raytracer::Ray;
using raytracer::Vector;

// One triangle A(0, 0, 0), B(4, 0, 0), C(0, 4, 0) in the plane z = 0.
// OBJ indices start at 1.
const std::string oneTriangle = "# a comment\n"
                                "v 0 0 0\n"
                                "v 4 0 0\n"
                                "v 0 4 0\n"
                                "f 1 2 3\n";

TEST_CASE("ObjLoader reads vertices and a face into a mesh", "[obj]") {
  auto green = std::make_shared<FlatShader>(Colour(0.0, 1.0, 0.0));
  std::istringstream input(oneTriangle);

  auto mesh = ObjLoader().read(input, green);

  REQUIRE(mesh.size() == 1);
  auto hit = mesh.hit(Ray(Vector(1.0, 1.0, -5.0), Vector(0.0, 0.0, 1.0)));
  REQUIRE(hit.has_value());
  REQUIRE_THAT(hit->t, WithinAbs(5.0, 1e-9));
  REQUIRE_THAT(hit->normal.z(), WithinAbs(1.0, 1e-9));
  REQUIRE(hit->material == green);
}

TEST_CASE("ObjLoader keeps only the vertex index of v/vt/vn", "[obj]") {
  std::istringstream input("v 0 0 0\nv 4 0 0\nv 0 4 0\n"
                           "vn 0 0 1\n"
                           "f 1/1/1 2//1 3/3\n");

  auto mesh = ObjLoader().read(input);

  REQUIRE(mesh.size() == 1);
}

TEST_CASE("ObjLoader splits a quad into 2 triangles", "[obj]") {
  // The square (0, 0, 0) to (4, 4, 0): the point (3, 3, 0) is only in the
  // second triangle 1, 3, 4.
  std::istringstream input("v 0 0 0\nv 4 0 0\nv 4 4 0\nv 0 4 0\n"
                           "f 1 2 3 4\n");

  auto mesh = ObjLoader().read(input);

  REQUIRE(mesh.size() == 2);
  REQUIRE(
      mesh.hit(Ray(Vector(3.0, 3.0, -5.0), Vector(0.0, 0.0, 1.0))).has_value());
}

TEST_CASE("ObjLoader rejects a face with a vertex that does not exist",
          "[obj]") {
  std::istringstream input("v 0 0 0\nv 4 0 0\nf 1 2 3\n");

  REQUIRE_THROWS_AS(ObjLoader().read(input), std::runtime_error);
}

TEST_CASE("ObjLoader loads a mesh from a file", "[obj]") {
  const std::string filename = "test_one_triangle.obj";
  std::ofstream(filename) << oneTriangle;

  auto mesh = ObjLoader().load(filename);
  std::remove(filename.c_str());

  REQUIRE(mesh.size() == 1);
}

TEST_CASE("ObjLoader rejects a file that does not exist", "[obj]") {
  REQUIRE_THROWS_AS(ObjLoader().load("no_such_model.obj"), std::runtime_error);
}
