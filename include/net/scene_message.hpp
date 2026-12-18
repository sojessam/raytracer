#pragma once

#include "io/scene_loader.hpp"
#include "net/message.hpp"

#include <filesystem>

namespace raytracer {

// The `scene` message of RFC 04: the scene file and each distinct model it
// names, once, under its exact `obj` string, all in base64. Read from the
// controller's disk. Throws std::runtime_error if part 01 refuses the scene or
// a model can't be read. The caller checks the 64 MiB limit (RFC 03, rule 2).
Message sceneMessage(const std::filesystem::path &scenePath);

// Reads a `scene` message with the rules of part 01, using only the models it
// carries, never the disk. Throws std::runtime_error if the scene or a model
// can't be decoded or used.
SceneFile readSceneMessage(const Message &message);

} // namespace raytracer
