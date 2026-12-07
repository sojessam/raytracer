#pragma once

#include "geometry/mesh.hpp"
#include "material/material.hpp"

#include <istream>
#include <memory>
#include <string>

namespace raytracer {

// Reads OBJ vertex positions and faces with positive vertex indices.
// Convex faces with more than three corners are triangulated in order.
// Comments and non-geometry records are ignored.
class ObjLoader {
public:
  // Throws std::runtime_error for unreadable files or invalid geometry records.
  Mesh load(const std::string &filepath,
            std::shared_ptr<Material> material = nullptr) const;

  // Throws std::runtime_error with the stream line for invalid geometry records.
  Mesh read(std::istream &input,
            std::shared_ptr<Material> material = nullptr) const;
};

} // namespace raytracer
