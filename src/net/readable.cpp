#include "readable.hpp"

#include <poll.h>

#include <algorithm>
#include <cerrno>
#include <cstring>
#include <stdexcept>
#include <string>

namespace raytracer {

bool readable(int socket, std::chrono::milliseconds timeout) {
  for (;;) {
    pollfd ready{socket, POLLIN, 0};
    const int result = ::poll(&ready, 1, static_cast<int>(std::max<long long>(timeout.count(), 0)));
    if (result >= 0) {
      return result > 0;
    }
    if (errno != EINTR) {
      throw std::runtime_error(std::string("poll: ") + std::strerror(errno));
    }
  }
}

} // namespace raytracer
