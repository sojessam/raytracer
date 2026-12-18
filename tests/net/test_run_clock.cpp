#include "net/run_clock.hpp"

#include <catch2/catch_test_macros.hpp>
#include <catch2/matchers/catch_matchers_string.hpp>

#include <chrono>
#include <thread>

using Catch::Matchers::Matches;
using raytracer::RunClock;

TEST_CASE("RunClock counts whole milliseconds since it started", "[net]") {
  const RunClock clock;
  REQUIRE(clock.ms() >= 0);

  std::this_thread::sleep_for(std::chrono::milliseconds(20));

  REQUIRE(clock.ms() >= 20);
}

TEST_CASE("RunClock writes started_at in UTC", "[net]") {
  const RunClock clock;

  REQUIRE_THAT(clock.startedAt("%Y-%m-%dT%H:%M:%SZ"),
               Matches("[0-9]{4}-[0-9]{2}-[0-9]{2}T[0-9]{2}:[0-9]{2}:[0-9]{2}Z"));
  REQUIRE_THAT(clock.startedAt("%Y%m%dT%H%M%SZ"), Matches("[0-9]{8}T[0-9]{6}Z"));
}
