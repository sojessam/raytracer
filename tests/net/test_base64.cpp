#include "net/base64.hpp"

#include <catch2/catch_test_macros.hpp>

#include <stdexcept>
#include <string>

using raytracer::decodeBase64;
using raytracer::encodeBase64;

TEST_CASE("base64 follows the RFC 4648 examples", "[net]") {
  REQUIRE(encodeBase64("") == "");
  REQUIRE(encodeBase64("f") == "Zg==");
  REQUIRE(encodeBase64("fo") == "Zm8=");
  REQUIRE(encodeBase64("foo") == "Zm9v");
  REQUIRE(encodeBase64("foobar") == "Zm9vYmFy");
  REQUIRE(decodeBase64("Zg==") == "f");
  REQUIRE(decodeBase64("Zm8=") == "fo");
  REQUIRE(decodeBase64("Zm9vYmFy") == "foobar");
}

TEST_CASE("base64 keeps every byte value", "[net]") {
  std::string bytes;
  for (int value = 0; value < 256; ++value) {
    bytes += static_cast<char>(value);
  }

  REQUIRE(decodeBase64(encodeBase64(bytes)) == bytes);
}

TEST_CASE("decodeBase64 refuses text that isn't padded base64", "[net]") {
  for (const char *text : {"Zg", "Zg=", "Z===", "Zm9v!A==", "Zg==Zm9v", "Z=g="}) {
    CAPTURE(text);
    CHECK_THROWS_AS(decodeBase64(text), std::runtime_error);
  }
}
