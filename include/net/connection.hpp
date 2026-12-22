#pragma once

#include <chrono>
#include <cstddef>
#include <optional>
#include <stdexcept>
#include <string>
#include <string_view>

namespace raytracer {

// When a read must give up. No deadline: wait as long as the connection is open.
using Deadline = std::optional<std::chrono::steady_clock::time_point>;

// The peer or the network closed the connection (RFC 06: `disconnect`).
struct Disconnected : std::runtime_error {
  using std::runtime_error::runtime_error;
};

struct ReadTimeout : std::runtime_error {
  using std::runtime_error::runtime_error;
};

// An open TCP connection, closed when destroyed. Throws Disconnected when the
// peer closes or the network fails, and ReadTimeout when the deadline passes.
class Connection {
public:
  static Connection to(const std::string &host, unsigned short port);

  explicit Connection(int socket);
  Connection(Connection &&other) noexcept;
  Connection &operator=(Connection &&other) noexcept;
  Connection(const Connection &) = delete;
  Connection &operator=(const Connection &) = delete;
  ~Connection();

  // Whether bytes arrive within the timeout, without reading them.
  bool readable(std::chrono::milliseconds timeout) const;
  void write(std::string_view bytes);
  // Reads exactly `size` bytes, however TCP cuts them.
  std::string read(std::size_t size, Deadline deadline = std::nullopt);

private:
  int _socket;
};

} // namespace raytracer
