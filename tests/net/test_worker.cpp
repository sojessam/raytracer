#include "net/listener.hpp"
#include "net/message.hpp"
#include "net/worker.hpp"

#include <catch2/catch_test_macros.hpp>
#include <catch2/matchers/catch_matchers_string.hpp>

#include <stdexcept>

using Catch::Matchers::ContainsSubstring;
using raytracer::Connection;
using raytracer::Listener;
using raytracer::Message;
using raytracer::Worker;

TEST_CASE("Worker says hello and returns the id of its welcome", "[net]") {
  Listener listener(0);
  Connection connection = Connection::to("127.0.0.1", listener.port());
  Connection controller = listener.accept();
  raytracer::sendMessage(controller, {{"type", "welcome"}, {"id", "7"}});

  const Worker worker("127.0.0.1", listener.port(), "rayban", "alice");

  REQUIRE(worker.join(connection) == "7");
  // Only the fields RFC 03 defines.
  REQUIRE(raytracer::receiveMessage(controller) == Message{{"type", "hello"},
                                                           {"version", 1},
                                                           {"group", "rayban"},
                                                           {"login", "alice"}});
}

TEST_CASE("Worker reports the reason of an error", "[net]") {
  Listener listener(0);
  Connection connection = Connection::to("127.0.0.1", listener.port());
  Connection controller = listener.accept();
  raytracer::sendMessage(controller,
                         {{"type", "error"}, {"reason", "unsupported version 2"}});

  const Worker worker("127.0.0.1", listener.port(), "rayban", "alice");

  REQUIRE_THROWS_WITH(worker.join(connection), ContainsSubstring("unsupported version 2"));
}

TEST_CASE("Worker needs a group and a login", "[net]") {
  REQUIRE_THROWS_AS(Worker("127.0.0.1", 4000, "", "alice"), std::invalid_argument);
  REQUIRE_THROWS_AS(Worker("127.0.0.1", 4000, "rayban", ""), std::invalid_argument);
}
