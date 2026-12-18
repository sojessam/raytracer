#pragma once

#include <string>
#include <string_view>

namespace raytracer {

// The SHA-256 of raw bytes (FIPS 180-4), as 64 lowercase hex digits.
std::string sha256(std::string_view bytes);

} // namespace raytracer
