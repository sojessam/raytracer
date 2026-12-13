#pragma once

#include <chrono>

namespace raytracer {

// Whether the socket has bytes to read, or a connection to accept, within the
// timeout. Throws std::runtime_error if poll fails.
bool readable(int socket, std::chrono::milliseconds timeout);

} // namespace raytracer
