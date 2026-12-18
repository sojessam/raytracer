#include "io/obj_loader.hpp"
#include "geometry/triangle.hpp"
#include "math/vector.hpp"

#include <array>
#include <charconv>
#include <cmath>
#include <cstddef>
#include <fstream>
#include <locale>
#include <sstream>
#include <stdexcept>
#include <string_view>
#include <utility>
#include <vector>

namespace raytracer {
namespace {

[[noreturn]] void invalidObj(const std::string &source, std::size_t lineNumber,
                             std::string_view reason) {
  throw std::runtime_error(source + ":" + std::to_string(lineNumber) + ": " +
                           std::string(reason));
}

Vector readVertex(std::istream &words, const std::string &source,
                  std::size_t lineNumber) {
  // A classic-locale stream, not std::from_chars: some standard libraries
  // (older libc++) lack from_chars for double. The classic locale keeps '.'
  // as the decimal separator whatever the user's locale.
  std::array<double, 3> coordinates;
  for (double &coordinate : coordinates) {
    std::string token;
    words >> token;
    std::istringstream number(token);
    number.imbue(std::locale::classic());
    if (!(number >> coordinate) || !number.eof() || !std::isfinite(coordinate)) {
      invalidObj(source, lineNumber, "vertex requires three finite coordinates");
    }
  }
  return Vector(coordinates[0], coordinates[1], coordinates[2]);
}

std::size_t vertexIndex(std::string_view corner, std::size_t vertexCount,
                        const std::string &source, std::size_t lineNumber) {
  // Only the vertex index is used in the i, i/t, i//n and i/t/n forms.
  // It starts at 1; a negative index counts back from the last vertex read.
  std::string_view text = corner.substr(0, corner.find('/'));
  if (text.starts_with('+')) {
    text.remove_prefix(1);
  }
  long long index = 0;
  const char *end = text.data() + text.size();
  const auto parsed = std::from_chars(text.data(), end, index);
  if (parsed.ec != std::errc{} || parsed.ptr != end || index == 0) {
    invalidObj(source, lineNumber,
               "invalid OBJ vertex index (expected a non-zero integer)");
  }
  const auto count = static_cast<long long>(vertexCount);
  const long long position = index > 0 ? index - 1 : count + index;
  if (position < 0 || position >= count) {
    invalidObj(source, lineNumber, "OBJ face uses a missing vertex");
  }
  return static_cast<std::size_t>(position);
}

// Reads the corners of an `f` record and appends its triangles.
void readFace(std::istream &words, const std::vector<Vector> &vertices,
              const std::shared_ptr<Material> &material,
              std::vector<Triangle> &triangles, const std::string &source,
              std::size_t lineNumber) {
  std::vector<std::size_t> corners;
  std::string corner;
  while (words >> corner) {
    corners.push_back(vertexIndex(corner, vertices.size(), source, lineNumber));
  }
  if (corners.size() < 3) {
    invalidObj(source, lineNumber, "OBJ face requires at least three vertices");
  }
  // Fan: (0, 1, 2), (0, 2, 3)... works for convex faces.
  for (std::size_t i = 2; i < corners.size(); ++i) {
    triangles.emplace_back(vertices[corners[0]], vertices[corners[i - 1]],
                           vertices[corners[i]], material);
  }
}

Mesh readMesh(std::istream &input, const std::string &source,
              const std::shared_ptr<Material> &material) {
  std::vector<Vector> vertices;
  std::vector<Triangle> triangles;

  std::string line;
  std::size_t lineNumber = 0;
  while (std::getline(input, line)) {
    ++lineNumber;
    if (const auto comment = line.find('#'); comment != std::string::npos) {
      line.erase(comment);
    }
    std::istringstream words(line);
    std::string keyword;
    words >> keyword;

    if (keyword == "v") {
      vertices.push_back(readVertex(words, source, lineNumber));
    } else if (keyword == "f") {
      readFace(words, vertices, material, triangles, source, lineNumber);
    }
  }

  if (input.bad() || !input.eof()) {
    invalidObj(source, lineNumber + 1, "could not read OBJ data");
  }
  return Mesh(std::move(triangles));
}

} // namespace

Mesh ObjLoader::load(const std::string &filepath,
                     std::shared_ptr<Material> material) const {
  std::ifstream file(filepath);
  if (!file) {
    throw std::runtime_error("Cannot open OBJ file: " + filepath);
  }
  return readMesh(file, filepath, material);
}

Mesh ObjLoader::read(std::istream &input,
                     std::shared_ptr<Material> material) const {
  return readMesh(input, "<stream>", material);
}

} // namespace raytracer
