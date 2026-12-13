#pragma once

#include "net/connection.hpp"

#include <string>

namespace raytracer {

// A worker connects to the controller and serves it (RFC 03).
class Worker {
public:
  // Throws std::invalid_argument if group or login is empty.
  Worker(std::string host, unsigned short port, std::string group, std::string login);

  // Never returns: after a render, or a failed, closed or refused connection,
  // waits 1 s and connects again, printing the reason (RFC 03, rule 7).
  [[noreturn]] void run() const;

  // Sends hello, then waits for welcome as long as the connection is open
  // (rules 3 and 6). Returns the worker's id. Throws std::runtime_error with
  // the reason of an error.
  std::string join(Connection &connection) const;

  // After welcome: reads the scene, then asks for tasks and renders them
  // until `done` (RFC 04). Throws std::runtime_error when the scene can't be
  // used, or the connection fails or carries an invalid message.
  void serve(Connection &connection) const;

private:
  std::string _host;
  unsigned short _port;
  std::string _group;
  std::string _login;
};

} // namespace raytracer
