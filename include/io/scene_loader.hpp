#pragma once

#include "render/camera.hpp"
#include "render/colour.hpp"
#include "scene/scene.hpp"

#include <filesystem>
#include <istream>

namespace raytracer {

struct SceneFile {
  Scene scene;
  Camera camera;
  unsigned int width;
  unsigned int height;
  int reflections;
  Colour background;
};

class SceneLoader {
public:
  SceneFile load(const std::filesystem::path &filepath) const;
  SceneFile read(std::istream &input,
                 const std::filesystem::path &sceneDirectory = {}) const;
};

} // namespace raytracer
