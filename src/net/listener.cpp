#include "net/listener.hpp"
#include "readable.hpp"

#include <arpa/inet.h>
#include <netinet/in.h>
#include <sys/socket.h>
#include <unistd.h>

#include <cerrno>
#include <cstring>
#include <stdexcept>
#include <string>

namespace raytracer {

Listener::Listener(unsigned short port) : _socket(::socket(AF_INET, SOCK_STREAM, 0)) {
  if (_socket < 0) {
    throw std::runtime_error(std::string("socket: ") + std::strerror(errno));
  }
  const int on = 1;
  ::setsockopt(_socket, SOL_SOCKET, SO_REUSEADDR, &on, sizeof on);

  sockaddr_in address{};
  address.sin_family = AF_INET;
  address.sin_addr.s_addr = htonl(INADDR_ANY);
  address.sin_port = htons(port);
  socklen_t size = sizeof address;
  auto *generic = reinterpret_cast<sockaddr *>(&address);
  if (::bind(_socket, generic, sizeof address) != 0 ||
      ::listen(_socket, SOMAXCONN) != 0 ||
      ::getsockname(_socket, generic, &size) != 0) {
    const std::string reason = std::strerror(errno);
    ::close(_socket);
    throw std::runtime_error("cannot listen on port " + std::to_string(port) + ": " + reason);
  }
  _port = ntohs(address.sin_port);
}

Listener::~Listener() { ::close(_socket); }

unsigned short Listener::port() const { return _port; }

bool Listener::waiting(std::chrono::milliseconds timeout) const {
  return readable(_socket, timeout);
}

Connection Listener::accept() {
  for (;;) {
    const int socket = ::accept(_socket, nullptr, nullptr);
    if (socket >= 0) {
      return Connection(socket);
    }
    if (errno != EINTR) {
      throw std::runtime_error(std::string("accept: ") + std::strerror(errno));
    }
  }
}

} // namespace raytracer
