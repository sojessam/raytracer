#pragma once

#include "net/connection.hpp"

#include <chrono>

namespace raytracer {

// Listens for TCP connections on every interface, until destroyed.
class Listener {
public:
  // Port 0 picks any free port: port() tells which.
  explicit Listener(unsigned short port);
  Listener(const Listener &) = delete;
  Listener &operator=(const Listener &) = delete;
  ~Listener();

  unsigned short port() const;
  // Whether a connection waits to be accepted within the timeout.
  bool waiting(std::chrono::milliseconds timeout) const;
  Connection accept();

private:
  int _socket;
  unsigned short _port;
};

} // namespace raytracer
