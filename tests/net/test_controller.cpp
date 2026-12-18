#include "net/controller.hpp"
#include "net/message.hpp"

#include <catch2/catch_test_macros.hpp>
#include <catch2/matchers/catch_matchers_string.hpp>

#include <chrono>
#include <string>

using Catch::Matchers::ContainsSubstring;
using raytracer::Connection;
using raytracer::Controller;
using raytracer::Message;

namespace {

const Message hello = {
    {"type", "hello"}, {"version", 1}, {"group", "rayban"}, {"login", "alice"}};

// Sends a hello with one field changed and returns the controller's refusal.
std::string refusal(const std::string &key, const Message &value) {
  Controller controller(0);
  Connection worker = Connection::to("127.0.0.1", controller.port());
  Message changed = hello;
  changed[key] = value;
  raytracer::sendMessage(worker, changed);

  REQUIRE_THROWS(controller.accept());
  const Message error = raytracer::receiveMessage(worker);
  REQUIRE(error["type"] == "error");
  REQUIRE_THROWS_WITH(worker.read(1), ContainsSubstring("closed"));
  return raytracer::textField(error, "reason");
}

} // namespace

TEST_CASE("Controller welcomes each connection with its own id", "[net]") {
  Controller controller(0);
  Connection first = Connection::to("127.0.0.1", controller.port());
  Connection second = Connection::to("127.0.0.1", controller.port());
  raytracer::sendMessage(first, hello);
  raytracer::sendMessage(second, hello); // Same login: another worker.

  const auto one = controller.accept();
  const auto two = controller.accept();

  REQUIRE(one.login == "alice");
  REQUIRE(one.group == "rayban");
  REQUIRE(one.id != two.id);
  REQUIRE(raytracer::receiveMessage(first) == Message{{"type", "welcome"}, {"id", one.id}});
  REQUIRE(raytracer::receiveMessage(second)["id"] == two.id);
}

TEST_CASE("Controller ignores fields it doesn't know in hello", "[net]") {
  Controller controller(0);
  Connection worker = Connection::to("127.0.0.1", controller.port());
  Message extra = hello;
  extra["colour"] = "blue";
  raytracer::sendMessage(worker, extra);

  REQUIRE(controller.accept().login == "alice");
}

TEST_CASE("Controller refuses a wrong hello with an error, then closes", "[net]") {
  REQUIRE(refusal("version", 2) == "unsupported version 2");
  REQUIRE(refusal("version", 1.0) == "unsupported version 1.0");
  REQUIRE(refusal("group", "") == "group must be a non-empty string");
  REQUIRE(refusal("login", 42) == "login must be a non-empty string");
  REQUIRE_THAT(refusal("type", "welcome"), ContainsSubstring("expected hello"));
}

TEST_CASE("Controller closes a connection without a hello in time", "[net]") {
  Controller controller(0, std::chrono::milliseconds(50));
  Connection worker = Connection::to("127.0.0.1", controller.port());
  worker.write(std::string("\0\0", 2)); // Half a length, then nothing.

  REQUIRE_THROWS_WITH(controller.accept(), ContainsSubstring("timed out"));
  REQUIRE(raytracer::receiveMessage(worker)["type"] == "error");
}
