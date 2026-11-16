#include "greeter.hpp"

#include <string>
#include <string_view>

namespace raytracer {

std::string greet(std::string_view name) {
    if (name.empty()) {
        return "Hello, World! Ready to trace rays.";
    }
    return "Hello, " + std::string(name) + "! Ready to trace rays.";
}

} // namespace raytracer

