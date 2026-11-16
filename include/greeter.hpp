#pragma once

#include <string>
#include <string_view>

namespace raytracer {

/// Returns a greeting message for the given target name.
[[nodiscard]] std::string greet(std::string_view name = "World");

} // namespace raytracer

