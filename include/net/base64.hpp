#pragma once

#include <string>
#include <string_view>

namespace raytracer {

// Standard base64 with padding (RFC 4648), for files and pixels in messages.
std::string encodeBase64(std::string_view bytes);
// Throws std::runtime_error on text that isn't padded base64.
std::string decodeBase64(std::string_view text);

} // namespace raytracer
