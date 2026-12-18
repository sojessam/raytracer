#pragma once

#include "net/connection.hpp"
#include "net/listener.hpp"

#include <chrono>
#include <string>

namespace raytracer {

// A worker the controller has welcomed, with its open connection.
struct WorkerConnection {
  std::string id;
  std::string group;
  std::string login;
  Connection connection;
};

// The controller listens for workers and answers their hello (RFC 03).
class Controller {
public:
  explicit Controller(unsigned short port,
                      std::chrono::milliseconds helloTimeout = std::chrono::seconds(10));

  unsigned short port() const;
  // Whether a worker waits to be accepted within the timeout.
  bool waiting(std::chrono::milliseconds timeout) const;

  // Accepts the next connection and answers its hello with welcome and a new
  // id (rule 4). Otherwise, or without a complete hello before the timeout,
  // sends error, closes the connection and throws std::runtime_error with the
  // reason (rule 5).
  WorkerConnection accept();

private:
  Listener _listener;
  std::chrono::milliseconds _helloTimeout;
  unsigned long _accepted = 0;
};

} // namespace raytracer
