#include "io/read_file.hpp"

#include <fstream>
#include <iterator>
#include <stdexcept>

namespace raytracer {

std::string readFile(const std::filesystem::path &path) {
  std::ifstream file(path, std::ios::binary);
  std::string bytes((std::istreambuf_iterator<char>(file)), std::istreambuf_iterator<char>());
  if (!file || file.bad()) {
    throw std::runtime_error("Cannot open " + path.string());
  }
  return bytes;
}

} // namespace raytracer
