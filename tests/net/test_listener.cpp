#include "net/listener.hpp"

#include <catch2/catch_test_macros.hpp>

using raytracer::Connection;
using raytracer::Listener;

TEST_CASE("Listener on port 0 picks a free port", "[net]") {
  const Listener listener(0);

  REQUIRE(listener.port() != 0);
}

TEST_CASE("Listener accepts a connection to its port", "[net]") {
  Listener listener(0);
  Connection client = Connection::to("127.0.0.1", listener.port());

  Connection server = listener.accept();
  client.write("ping");

  REQUIRE(server.read(4) == "ping");
}
