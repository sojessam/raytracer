#pragma once

#include "render/camera.hpp"
#include "render/ray_tracer.hpp"
#include "scene/scene.hpp"

#include <filesystem>
#include <istream>
#include <string>
#include <vector>

namespace raytracer {

struct SceneFile {
  Scene scene;
  Camera camera;
  unsigned int width;
  unsigned int height;
  RayTracer tracer;
  // Fields ignored from a newer minor version, for the user to read.
  std::vector<std::string> warnings;
};

// Reads scene format 1.x (RFC 01, ADR 0014). Checks what the domain cannot:
// the version, required, unknown and repeated fields, JSON types, whole
// numbers, colour components in [0, 1] and model paths. The domain
// constructors check the other values; their errors are reported with the
// JSON field (ADR 0012).
class SceneLoader {
public:
  SceneFile load(const std::filesystem::path &filepath) const;
  SceneFile read(std::istream &input,
                 const std::filesystem::path &sceneDirectory = {}) const;
};

} // namespace raytracer
