#include "net/listener.hpp"
#include "net/message.hpp"

#include <catch2/catch_test_macros.hpp>
#include <catch2/matchers/catch_matchers_string.hpp>

#include <string>

using Catch::Matchers::ContainsSubstring;
using raytracer::Connection;
using raytracer::Listener;
using raytracer::Message;

namespace {

// Two ends of one TCP connection.
struct Pair {
  Listener listener{0};
  Connection client = Connection::to("127.0.0.1", listener.port());
  Connection server = listener.accept();
};

std::string length(unsigned char a, unsigned char b, unsigned char c, unsigned char d) {
  return std::string{static_cast<char>(a), static_cast<char>(b), static_cast<char>(c),
                     static_cast<char>(d)};
}

} // namespace

TEST_CASE("sendMessage writes a big-endian length, then the JSON", "[net]") {
  Pair pair;

  raytracer::sendMessage(pair.client, {{"type", "welcome"}, {"id", "7"}});

  const std::string json = R"({"id":"7","type":"welcome"})";
  REQUIRE(pair.server.read(4) == length(0, 0, 0, json.size()));
  REQUIRE(pair.server.read(json.size()) == json);
}

TEST_CASE("receiveMessage reads the RFC 03 hello example", "[net]") {
  Pair pair;
  const std::string hello =
      R"({"type": "hello", "version": 1, "group": "rayban", "login": "alice"})";
  REQUIRE(hello.size() == 68);

  pair.client.write(length(0x00, 0x00, 0x00, 0x44) + hello);
  const Message message = raytracer::receiveMessage(pair.server);

  REQUIRE(message["type"] == "hello");
  REQUIRE(message["login"] == "alice");
}

TEST_CASE("receiveMessage refuses bytes that aren't a message", "[net]") {
  const auto refuses = [](const std::string &bytes, const std::string &reason) {
    Pair pair;
    pair.client.write(bytes);
    REQUIRE_THROWS_WITH(raytracer::receiveMessage(pair.server), ContainsSubstring(reason));
  };
  const auto framed = [](const std::string &json) {
    return length(0, 0, 0, json.size()) + json;
  };

  refuses(length(0, 0, 0, 0), "invalid message length 0");
  refuses(length(0x04, 0, 0, 1), "invalid message length 67108865");
  refuses(framed("not json"), "not a message");
  refuses(framed("[1, 2]"), "not a message");
  refuses(framed(R"({"id": "7"})"), "not a message");
  refuses(framed(R"({"type": 3})"), "not a message");
  refuses(framed("{\"type\": \"\xff\"}"), "not a message");
}

TEST_CASE("textField requires a non-empty string", "[net]") {
  const Message message = {{"type", "error"}, {"reason", ""}, {"id", 7}};

  REQUIRE(raytracer::textField(message, "type") == "error");
  REQUIRE_THROWS_WITH(raytracer::textField(message, "reason"),
                      "reason must be a non-empty string");
  REQUIRE_THROWS(raytracer::textField(message, "id"));
  REQUIRE_THROWS(raytracer::textField(message, "login"));
}
