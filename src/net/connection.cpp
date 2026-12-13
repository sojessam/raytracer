#include "net/connection.hpp"

#include <netdb.h>
#include <poll.h>
#include <sys/socket.h>
#include <unistd.h>

#include <algorithm>
#include <cerrno>
#include <cstring>
#include <memory>
#include <stdexcept>
#include <utility>

namespace raytracer {
namespace {

#ifdef MSG_NOSIGNAL
constexpr int sendFlags = MSG_NOSIGNAL; // A closed peer is an error, not SIGPIPE.
#else
constexpr int sendFlags = 0;
#endif

std::runtime_error systemError(const std::string &what) {
  return std::runtime_error(what + ": " + std::strerror(errno));
}

// Returns once the socket has bytes to read; throws when the deadline passes.
void waitUntil(int socket, std::chrono::steady_clock::time_point deadline) {
  using namespace std::chrono;
  for (;;) {
    const auto left = duration_cast<milliseconds>(deadline - steady_clock::now());
    pollfd ready{socket, POLLIN, 0};
    const int result = ::poll(&ready, 1, static_cast<int>(std::max<long long>(left.count(), 0)));
    if (result > 0) {
      return;
    }
    if (result == 0) {
      throw std::runtime_error("timed out");
    }
    if (errno != EINTR) {
      throw systemError("poll");
    }
  }
}

} // namespace

Connection Connection::to(const std::string &host, unsigned short port) {
  addrinfo hints{};
  hints.ai_family = AF_UNSPEC;
  hints.ai_socktype = SOCK_STREAM;
  addrinfo *found = nullptr;
  const std::string service = std::to_string(port);
  if (const int error = ::getaddrinfo(host.c_str(), service.c_str(), &hints, &found);
      error != 0) {
    throw std::runtime_error("cannot resolve " + host + ": " + ::gai_strerror(error));
  }
  const std::unique_ptr<addrinfo, decltype(&::freeaddrinfo)> addresses(found, ::freeaddrinfo);

  std::string reason = "no address";
  for (const addrinfo *address = found; address != nullptr; address = address->ai_next) {
    Connection connection(::socket(address->ai_family, address->ai_socktype,
                                   address->ai_protocol));
    if (::connect(connection._socket, address->ai_addr, address->ai_addrlen) == 0) {
      return connection;
    }
    reason = std::strerror(errno);
  }
  throw std::runtime_error("cannot connect to " + host + ":" + service + ": " + reason);
}

Connection::Connection(int socket) : _socket(socket) {
  if (_socket < 0) {
    throw systemError("socket");
  }
#ifdef SO_NOSIGPIPE
  const int on = 1;
  ::setsockopt(_socket, SOL_SOCKET, SO_NOSIGPIPE, &on, sizeof on);
#endif
}

Connection::Connection(Connection &&other) noexcept
    : _socket(std::exchange(other._socket, -1)) {}

Connection &Connection::operator=(Connection &&other) noexcept {
  std::swap(_socket, other._socket);
  return *this;
}

Connection::~Connection() {
  if (_socket >= 0) {
    ::close(_socket);
  }
}

void Connection::write(std::string_view bytes) {
  while (!bytes.empty()) {
    const auto sent = ::send(_socket, bytes.data(), bytes.size(), sendFlags);
    if (sent < 0) {
      if (errno == EINTR) {
        continue;
      }
      throw systemError("send");
    }
    bytes.remove_prefix(static_cast<std::size_t>(sent));
  }
}

std::string Connection::read(std::size_t size, Deadline deadline) {
  std::string bytes(size, '\0');
  std::size_t received = 0;
  while (received < size) {
    if (deadline) {
      waitUntil(_socket, *deadline);
    }
    const auto count = ::recv(_socket, bytes.data() + received, size - received, 0);
    if (count == 0) {
      throw std::runtime_error("connection closed");
    }
    if (count < 0) {
      if (errno == EINTR) {
        continue;
      }
      throw systemError("receive");
    }
    received += static_cast<std::size_t>(count);
  }
  return bytes;
}

} // namespace raytracer
