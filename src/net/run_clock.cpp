#include "net/run_clock.hpp"

#include <ctime>

namespace raytracer {

RunClock::RunClock()
    : _startedAt(std::chrono::system_clock::now()), _start(std::chrono::steady_clock::now()) {}

long long RunClock::ms() const {
  using namespace std::chrono;
  return duration_cast<milliseconds>(steady_clock::now() - _start).count();
}

std::string RunClock::startedAt(const char *format) const {
  const std::time_t seconds = std::chrono::system_clock::to_time_t(_startedAt);
  std::tm utc{};
  gmtime_r(&seconds, &utc);
  char text[32];
  return std::string(text, std::strftime(text, sizeof text, format, &utc));
}

} // namespace raytracer
