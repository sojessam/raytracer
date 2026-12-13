#include "net/connection.hpp"
#include "net/listener.hpp"

#include <catch2/catch_test_macros.hpp>
#include <catch2/matchers/catch_matchers_string.hpp>

#include <chrono>
#include <stdexcept>

using Catch::Matchers::ContainsSubstring;
using raytracer::Connection;
using raytracer::Listener;

TEST_CASE("Connection reads exactly the bytes asked, however they were written",
          "[net]") {
  Listener listener(0);
  Connection client = Connection::to("127.0.0.1", listener.port());
  Connection server = listener.accept();

  client.write("hel");
  client.write("lo world");

  REQUIRE(server.read(5) == "hello");
  REQUIRE(server.read(6) == " world");
}

TEST_CASE("Connection reports a peer that closes", "[net]") {
  Listener listener(0);
  Connection server = [&] {
    Connection client = Connection::to("127.0.0.1", listener.port());
    return listener.accept();
  }();

  REQUIRE_THROWS_WITH(server.read(1), ContainsSubstring("closed"));
}

TEST_CASE("Connection gives up reading at its deadline", "[net]") {
  Listener listener(0);
  Connection client = Connection::to("127.0.0.1", listener.port());
  Connection server = listener.accept();
  client.write("a");

  const auto soon = std::chrono::steady_clock::now() + std::chrono::milliseconds(50);
  REQUIRE_THROWS_WITH(server.read(2, soon), ContainsSubstring("timed out"));
}

TEST_CASE("Connection reports an address it cannot reach", "[net]") {
  const unsigned short closedPort = [] { return Listener(0).port(); }();

  REQUIRE_THROWS_AS(Connection::to("127.0.0.1", closedPort), std::runtime_error);
}
