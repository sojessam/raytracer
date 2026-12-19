#include "net/base64.hpp"

#include <algorithm>
#include <cstdint>
#include <stdexcept>

namespace raytracer {
namespace {

constexpr std::string_view alphabet =
    "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789+/";

} // namespace

std::string encodeBase64(std::string_view bytes) {
  std::string text;
  text.reserve((bytes.size() + 2) / 3 * 4);
  for (std::size_t i = 0; i < bytes.size(); i += 3) {
    const std::size_t count = std::min<std::size_t>(3, bytes.size() - i);
    std::uint32_t group = 0;
    for (std::size_t j = 0; j < 3; ++j) {
      group = (group << 8) | (j < count ? static_cast<unsigned char>(bytes[i + j]) : 0);
    }
    for (std::size_t j = 0; j < 4; ++j) {
      text += j <= count ? alphabet[(group >> (18 - 6 * j)) & 63] : '=';
    }
  }
  return text;
}

std::string decodeBase64(std::string_view text) {
  if (text.size() % 4 != 0) {
    throw std::runtime_error("invalid base64: its length is not a multiple of 4");
  }
  std::string bytes;
  bytes.reserve(text.size() / 4 * 3);
  for (std::size_t i = 0; i < text.size(); i += 4) {
    const bool last = i + 4 == text.size();
    std::uint32_t group = 0;
    std::size_t padding = 0;
    for (std::size_t j = 0; j < 4; ++j) {
      const char c = text[i + j];
      // Padding: only at the end, as "x==" or "xx=".
      if (c == '=' && last && j >= 2 && text[i + 3] == '=') {
        ++padding;
        group <<= 6;
        continue;
      }
      const auto value = alphabet.find(c);
      if (value == std::string_view::npos || padding > 0) {
        throw std::runtime_error("invalid base64 character");
      }
      group = (group << 6) | static_cast<std::uint32_t>(value);
    }
    for (std::size_t j = 0; j < 3 - padding; ++j) {
      bytes += static_cast<char>(group >> (16 - 8 * j));
    }
  }
  return bytes;
}

} // namespace raytracer
