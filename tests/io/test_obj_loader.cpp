#include "io/obj_loader.hpp"
#include "material/flat_shader.hpp"
#include "math/ray.hpp"
#include "math/vector.hpp"
#include "render/colour.hpp"

#include <catch2/catch_test_macros.hpp>
#include <catch2/matchers/catch_matchers_exception.hpp>
#include <catch2/matchers/catch_matchers_floating_point.hpp>
#include <catch2/matchers/catch_matchers_string.hpp>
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

TEST_CASE("ObjLoader counts negative indices back from the last vertex",
          "[obj]") {
  // -3, -2 and -1 are the last three vertices: the triangle A, B, C.
  std::istringstream input("v 9 9 9\nv 0 0 0\nv 4 0 0\nv 0 4 0\n"
                           "f -3 -2 -1\n");

  auto mesh = ObjLoader().read(input);

  REQUIRE(mesh.size() == 1);
  REQUIRE(mesh.hit(Ray(Vector(1, 1, -5), Vector(0, 0, 1))).has_value());
}

TEST_CASE("ObjLoader splits a quad into 2 triangles", "[obj]") {
  std::istringstream input("v 0 0 0\nv 4 0 0\nv 4 4 0\nv 0 4 0\n"
                           "f 1 2 3 4\n");

  auto mesh = ObjLoader().read(input);

  REQUIRE(mesh.size() == 2);
  // The two rays hit opposite sides of the diagonal shared by the triangles.
  REQUIRE(mesh.hit(Ray(Vector(3, 1, -5), Vector(0, 0, 1))).has_value());
  REQUIRE(mesh.hit(Ray(Vector(1, 3, -5), Vector(0, 0, 1))).has_value());
}

TEST_CASE("ObjLoader ignores inline comments while keeping vertex fields",
          "[obj]") {
  std::istringstream input("v 0 0 0 1 # optional fourth field\n"
                           "v 4 0 0\nv 0 4 0\n"
                           "f +1 2 3 # triangle\n");

  const auto mesh = ObjLoader().read(input);

  REQUIRE(mesh.size() == 1);
  REQUIRE(mesh.hit(Ray(Vector(1, 1, -5), Vector(0, 0, 1))).has_value());
}

TEST_CASE("ObjLoader rejects invalid vertex coordinates with a line number",
          "[obj]") {
  using Catch::Matchers::ContainsSubstring;
  using Catch::Matchers::MessageMatches;

  for (const std::string vertex :
       {"v 0 0", "v typo 0 0", "v 0 0 1junk", "v 1e999 0 0"}) {
    CAPTURE(vertex);
    std::istringstream input("# vertices\n" + vertex + "\n");

    CHECK_THROWS_MATCHES(ObjLoader().read(input), std::runtime_error,
                         MessageMatches(ContainsSubstring("<stream>:2:")));
  }
}

TEST_CASE("ObjLoader rejects incomplete faces and malformed indices", "[obj]") {
  using Catch::Matchers::ContainsSubstring;
  using Catch::Matchers::MessageMatches;

  const std::string vertices = "v 0 0 0\nv 4 0 0\nv 0 4 0\n";
  for (const std::string face :
       {"f 1 2", "f 1junk 2 3", "f xyz 2 3", "f 9999999999999999999999 2 3",
        "f 0 2 3", "f -4 -2 -1"}) {
    CAPTURE(face);
    std::istringstream input(vertices + face + "\n");

    CHECK_THROWS_MATCHES(ObjLoader().read(input), std::runtime_error,
                         MessageMatches(ContainsSubstring("<stream>:4:")));
  }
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

TEST_CASE("ObjLoader reports the file and line of an invalid record", "[obj]") {
  using Catch::Matchers::ContainsSubstring;
  using Catch::Matchers::MessageMatches;
  const std::string filename = "obj_loader_invalid_vertex.obj";
  std::ofstream(filename) << "# invalid vertex\nv 0 0\n";

  CHECK_THROWS_MATCHES(ObjLoader().load(filename), std::runtime_error,
                       MessageMatches(ContainsSubstring(filename + ":2:")));
  std::remove(filename.c_str());
}
