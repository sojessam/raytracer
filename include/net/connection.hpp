#pragma once

#include <chrono>
#include <cstddef>
#include <optional>
#include <string>
#include <string_view>

namespace raytracer {

// When a read must give up. No deadline: wait as long as the connection is open.
using Deadline = std::optional<std::chrono::steady_clock::time_point>;

// An open TCP connection, closed when destroyed. Throws std::runtime_error
// when the peer closes, the network fails or the deadline passes.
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
