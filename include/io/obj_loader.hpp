#pragma once

#include "geometry/mesh.hpp"
#include "material/material.hpp"
#include "math/vector.hpp"

#include <istream>
#include <memory>
#include <string>

namespace raytracer {

// Reads the geometry of a Wavefront OBJ file: vertices ("v x y z") and faces
// ("f 1 2 3"). A face with more than 3 corners is split into triangles.
// Every other line (normals, texture coordinates, materials...) is ignored.
class ObjLoader {
public:
  // Throws std::runtime_error if the file cannot be opened or is invalid
  Mesh load(const std::string &filepath,
            std::shared_ptr<Material> material = nullptr,
            const Vector &position = Vector()) const;

  // Throws std::runtime_error if a face uses a vertex that does not exist
  Mesh read(std::istream &input,
            std::shared_ptr<Material> material = nullptr,
            const Vector &position = Vector()) const;
};

} // namespace raytracer
