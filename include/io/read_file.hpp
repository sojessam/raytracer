#pragma once

#include <filesystem>
#include <string>

namespace raytracer {

// The bytes of a file. Throws std::runtime_error if it cannot be read.
std::string readFile(const std::filesystem::path &path);

} // namespace raytracer
