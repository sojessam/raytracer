#include "io/read_file.hpp"

#include <catch2/catch_test_macros.hpp>

#include <filesystem>
#include <fstream>
#include <stdexcept>
#include <string>

TEST_CASE("readFile gives the exact bytes of a file", "[io]") {
  const auto path = std::filesystem::temp_directory_path() / "raytracer-read-file.bin";
  const std::string bytes("a\0b\r\n\xff", 6);
  std::ofstream(path, std::ios::binary) << bytes;

  REQUIRE(raytracer::readFile(path) == bytes);
  std::filesystem::remove(path);
}

TEST_CASE("readFile refuses a file it cannot read", "[io]") {
  REQUIRE_THROWS_AS(raytracer::readFile("no-such-file.obj"), std::runtime_error);
}
