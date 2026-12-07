#pragma once

#include "render/camera.hpp"
#include "render/ray_tracer.hpp"
#include "scene/scene.hpp"

#include <filesystem>
#include <istream>

namespace raytracer {

struct SceneFile {
  Scene scene;
  Camera camera;
  unsigned int width;
  unsigned int height;
  RayTracer tracer;
};

// Checks the JSON types and the fields the domain cannot: required fields,
// integers and colour components in [0, 1]. The domain constructors check the
// other values; their errors are reported with the JSON field (ADR 0012).
class SceneLoader {
public:
  SceneFile load(const std::filesystem::path &filepath) const;
  SceneFile read(std::istream &input,
                 const std::filesystem::path &sceneDirectory = {}) const;
};

} // namespace raytracer
