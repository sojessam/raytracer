#include "net/base64.hpp"
#include "net/listener.hpp"
#include "net/worker_session.hpp"

#include <catch2/catch_test_macros.hpp>

#include <chrono>
#include <string>
#include <thread>

using raytracer::Connection;
using raytracer::Listener;
using raytracer::Message;
using raytracer::RenderJob;

namespace {

const Message scene = {{"type", "scene"}, {"scene", "e30="}, {"files", Message::array()}};
const Message ready = {{"type", "ready"}};

// The controller's session on one thread; the test plays the worker.
struct Session {
  RenderJob job;
  Listener listener{0};
  Connection worker = Connection::to("127.0.0.1", listener.port());
  Connection controller = listener.accept();
  std::thread thread;

  Session(unsigned int width, unsigned int height, unsigned int tileSize = 64)
      : job(width, height, tileSize) {}
  // The controller's end closes when the session ends, as in the controller.
  void start() {
    thread = std::thread([this, connection = std::move(controller)]() mutable {
      try {
        raytracer::serveWorker(connection, job, scene);
      } catch (const std::exception &) {
      }
    });
  }
  ~Session() {
    { const Connection closing = std::move(worker); } // The worker leaves.
    thread.join();
  }

  Message ask(const Message &message) {
    raytracer::sendMessage(worker, message);
    return raytracer::receiveMessage(worker);
  }
};

Message result(const Message &task, unsigned int width, const std::string &rgb) {
  return {{"type", "result"}, {"id", task["id"]}, {"width", width},
          {"height", task["height"]}, {"pixels", raytracer::encodeBase64(rgb)}};
}

} // namespace

TEST_CASE("serveWorker sends the scene, then one task per ready", "[net]") {
  Session session(2, 1, 1);
  session.start();
  REQUIRE(raytracer::receiveMessage(session.worker) == scene);

  const Message task = session.ask(ready);

  REQUIRE(task == Message{{"type", "task"}, {"id", "t-0001"}, {"x", 0}, {"y", 0},
                          {"width", 1}, {"height", 1}});
}

TEST_CASE("serveWorker ignores a ready while the worker has a task", "[net]") {
  Session session(1, 1);
  session.start();
  raytracer::receiveMessage(session.worker);
  const Message task = session.ask(ready);

  raytracer::sendMessage(session.worker, ready);
  raytracer::sendMessage(session.worker, ready);

  REQUIRE_FALSE(session.worker.readable(std::chrono::milliseconds(200)));
  raytracer::sendMessage(session.worker, result(task, 1, "\x01\x02\x03"));
  REQUIRE(session.ask(ready)["type"] == "done");
}

TEST_CASE("serveWorker places a result, then says done when the render is", "[net]") {
  Session session(1, 1);
  session.start();
  raytracer::receiveMessage(session.worker);
  const Message task = session.ask(ready);

  raytracer::sendMessage(session.worker, result(task, 1, "\x01\x02\x03"));

  REQUIRE(session.ask(ready)["type"] == "done");
  REQUIRE(session.job.finished());
  REQUIRE_THROWS(session.worker.read(1)); // Closed after done.
}

TEST_CASE("serveWorker gives back a task whose result fails the format checks",
          "[net]") {
  Session session(2, 1, 1);
  session.start();
  raytracer::receiveMessage(session.worker);
  const Message task = session.ask(ready);

  raytracer::sendMessage(session.worker, result(task, 2, "\x01\x02\x03"));
  const Message again = session.ask(ready);
  raytracer::sendMessage(session.worker, result(again, 1, "\x01\x02"));
  const Message third = session.ask(ready);

  REQUIRE(again["id"] == task["id"]);
  REQUIRE(third["id"] == task["id"]);
  REQUIRE_FALSE(session.job.finished());
}

TEST_CASE("serveWorker gives back a task the worker can't render", "[net]") {
  Session session(1, 1);
  session.start();
  raytracer::receiveMessage(session.worker);
  const Message task = session.ask(ready);

  raytracer::sendMessage(session.worker,
                         {{"type", "task-error"}, {"id", task["id"]}, {"reason", "busy"}});

  REQUIRE(session.ask(ready) == task);
}

TEST_CASE("serveWorker says idle while other workers have the last tiles", "[net]") {
  Session session(1, 1);
  session.job.take();
  session.start();
  raytracer::receiveMessage(session.worker);

  REQUIRE(session.ask(ready)["type"] == "idle");
}
