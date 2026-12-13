#include "net/listener.hpp"
#include "net/message.hpp"
#include "net/worker.hpp"

#include <catch2/catch_test_macros.hpp>
#include <catch2/matchers/catch_matchers_string.hpp>

#include "io/scene_loader.hpp"
#include "net/base64.hpp"
#include "net/scene_message.hpp"
#include "render/colour.hpp"

#include <chrono>
#include <filesystem>
#include <initializer_list>
#include <stdexcept>
#include <string>
#include <thread>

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

namespace {

const auto fixture = std::filesystem::path(__FILE__).parent_path().parent_path() /
                     "io/fixtures/placed_mesh.json"; // 64 x 32
const Message ready = {{"type", "ready"}};

Message task(const std::string &id, unsigned int x, unsigned int y, unsigned int width,
             unsigned int height) {
  return {{"type", "task"}, {"id", id}, {"x", x}, {"y", y}, {"width", width},
          {"height", height}};
}

// A worker serving on its own thread after welcome; the test plays the controller.
struct Serving {
  Listener listener{0};
  Connection worker = Connection::to("127.0.0.1", listener.port());
  Connection controller = listener.accept();
  std::thread thread;

  Serving() {
    thread = std::thread([connection = std::move(worker)]() mutable {
      try {
        Worker("127.0.0.1", 1, "rayban", "alice").serve(connection);
      } catch (const std::exception &) {
      }
    });
    raytracer::sendMessage(controller, raytracer::sceneMessage(fixture));
  }
  ~Serving() {
    { const Connection closing = std::move(controller); } // The controller goes.
    thread.join();
  }

  Message receive() { return raytracer::receiveMessage(controller); }
};

} // namespace

TEST_CASE("Worker renders the rectangle it is given, in the whole image", "[net]") {
  Serving serving;
  REQUIRE(serving.receive() == ready);

  raytracer::sendMessage(serving.controller, task("t-0042", 30, 10, 3, 2));
  const Message result = serving.receive();

  REQUIRE(result["type"] == "result");
  REQUIRE(result["id"] == "t-0042");
  REQUIRE(result["width"] == 3);
  REQUIRE(result["height"] == 2);
  const std::string rgb = raytracer::decodeBase64(result["pixels"].get<std::string>());
  REQUIRE(rgb.size() == 3 * 2 * 3);
  const auto file = raytracer::SceneLoader().load(fixture);
  const auto image = file.tracer.render(file.camera, file.scene, file.width, file.height);
  std::size_t at = 0;
  for (unsigned int row = 10; row < 12; ++row) {
    for (unsigned int column = 30; column < 33; ++column) {
      const auto pixel = image.pixel(column, row);
      for (const double component : {pixel.r(), pixel.g(), pixel.b()}) {
        CHECK(static_cast<unsigned char>(rgb[at++]) == raytracer::toByte(component));
      }
    }
  }
  REQUIRE(serving.receive() == ready);
}

TEST_CASE("Worker answers busy to a task that came while it rendered", "[net]") {
  Serving serving;
  REQUIRE(serving.receive() == ready);

  // Both tasks in one write: the second is there before the first is done.
  std::string bytes;
  for (const Message &message : {task("t-0001", 0, 0, 2, 2), task("t-0002", 2, 0, 2, 2)}) {
    const std::string json = message.dump();
    for (const int shift : {24, 16, 8, 0}) {
      bytes += static_cast<char>(json.size() >> shift);
    }
    bytes += json;
  }
  serving.controller.write(bytes);

  REQUIRE(serving.receive()["id"] == "t-0001");
  REQUIRE(serving.receive() ==
          Message{{"type", "task-error"}, {"id", "t-0002"}, {"reason", "busy"}});
  REQUIRE(serving.receive() == ready);
}

TEST_CASE("Worker answers task-error to a rectangle outside the image", "[net]") {
  Serving serving;
  serving.receive();

  raytracer::sendMessage(serving.controller, task("t-0009", 60, 0, 8, 8));

  const Message answer = serving.receive();
  REQUIRE(answer["type"] == "task-error");
  REQUIRE(answer["id"] == "t-0009");
}

TEST_CASE("Worker asks again 200 ms after idle, and 1 s after no answer", "[net]") {
  using namespace std::chrono;
  Serving serving;
  serving.receive();

  auto start = steady_clock::now();
  raytracer::sendMessage(serving.controller, {{"type", "idle"}});
  REQUIRE(serving.receive() == ready);
  REQUIRE(steady_clock::now() - start >= milliseconds(200));

  start = steady_clock::now();
  REQUIRE(serving.receive() == ready); // Not answered: the same request again.
  REQUIRE(steady_clock::now() - start >= milliseconds(900));
}

TEST_CASE("Worker stops serving after done", "[net]") {
  Serving serving;
  serving.receive();

  raytracer::sendMessage(serving.controller, {{"type", "done"}});

  REQUIRE_THROWS(serving.controller.read(1)); // The worker closed its end.
}
