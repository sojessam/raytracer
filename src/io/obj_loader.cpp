#include "io/obj_loader.hpp"
#include "geometry/triangle.hpp"
#include "math/vector.hpp"

#include <fstream>
#include <sstream>
#include <stdexcept>
#include <vector>

namespace raytracer {

Mesh ObjLoader::load(const std::string &filepath,
                     std::shared_ptr<Material> material,
                     const Vector &position) const {
  std::ifstream file(filepath);
  if (!file) {
    throw std::runtime_error("Cannot open OBJ file: " + filepath);
  }
  return read(file, std::move(material), position);
}

Mesh ObjLoader::read(std::istream &input,
                     std::shared_ptr<Material> material,
                     const Vector &position) const {
  std::vector<Vector> vertices;
  std::vector<Triangle> triangles;

  std::string line;
  while (std::getline(input, line)) {
    std::istringstream words(line);
    std::string keyword;
    words >> keyword;

    if (keyword == "v") {
      double x = 0.0, y = 0.0, z = 0.0;
      words >> x >> y >> z;
      vertices.push_back(Vector(x, y, z) + position);
    } else if (keyword == "f") {
      // "7", "7/1" and "7/1/3" all name vertex 7: stoi stops at the '/'.
      std::vector<Vector> corners;
      std::string corner;
      while (words >> corner) {
        int index = std::stoi(corner);
        if (index < 1 || index > static_cast<int>(vertices.size())) {
          throw std::runtime_error("OBJ face uses a missing vertex: " + line);
        }
        corners.push_back(vertices[index - 1]);
      }
      // Fan: (0, 1, 2), (0, 2, 3)... works for convex faces.
      for (std::size_t i = 2; i < corners.size(); ++i) {
        triangles.emplace_back(corners[0], corners[i - 1], corners[i],
                               material);
      }
    }
  }

  return Mesh(std::move(triangles));
}

} // namespace raytracer
