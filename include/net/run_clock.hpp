#pragma once

#include <chrono>
#include <string>

namespace raytracer {

// The controller's clock, the only one of a run (RFC 06, 6.1): an instant in
// UTC, `started_at`, then whole milliseconds since it.
class RunClock {
public:
  RunClock();

  // Milliseconds since started_at, at least 0.
  long long ms() const;
  // started_at in UTC, with an strftime format such as "%Y%m%dT%H%M%SZ".
  std::string startedAt(const char *format) const;

private:
  std::chrono::system_clock::time_point _startedAt;
  std::chrono::steady_clock::time_point _start;
};

} // namespace raytracer
