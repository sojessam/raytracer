#include "net/base64.hpp"
#include "net/listener.hpp"
#include "net/worker_session.hpp"

#include <catch2/catch_test_macros.hpp>
#include <catch2/generators/catch_generators.hpp>

#include <chrono>
#include <sstream>
#include <string>
#include <thread>

using raytracer::Connection;
using raytracer::Listener;
using raytracer::Message;
using raytracer::RenderJob;
using raytracer::Report;

namespace {

const Message scene = {{"type", "scene"}, {"scene", "e30="}, {"files", Message::array()}};
const Message ready = {{"type", "ready"}};

// The controller's session on one thread; the test plays the worker.
struct Session {
  RenderJob job;
  raytracer::RunClock clock;
  std::ostringstream out;
  raytracer::RunReport report{out, clock, {}, job.tiles()};
  Listener listener{0};
  Connection worker = Connection::to("127.0.0.1", listener.port());
  Connection controller = listener.accept();
  std::thread thread;

  Session(unsigned int width, unsigned int height, unsigned int tileSize = 64)
      : job(width, height, tileSize) {}
  // The controller's end closes when the session ends, as in the controller.
  void start(std::chrono::milliseconds silenceTimeout = std::chrono::seconds(15)) {
    report.joined("w", "group", "login");
    thread = std::thread([this, silenceTimeout, connection = std::move(controller)]() mutable {
      try {
        raytracer::serveWorker(connection, "w", job, report, scene, silenceTimeout);
      } catch (const std::exception &) {
      }
    });
  }
  // The worker leaves; the report's tasks once the session has ended.
  Report tasks() {
    { const Connection closing = std::move(worker); }
    if (thread.joinable()) {
      thread.join();
    }
    return report.json(0, 0, 0)["tasks"];
  }
  ~Session() { tasks(); }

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

TEST_CASE("serveWorker reports each attempt's outcome", "[net]") {
  Session session(1, 1);
  session.start();
  raytracer::receiveMessage(session.worker);

  const Message task = session.ask(ready);
  raytracer::sendMessage(session.worker,
                         {{"type", "task-error"}, {"id", task["id"]}, {"reason", "busy"}});
  session.ask(ready);
  raytracer::sendMessage(session.worker, result(task, 1, "\x01"));
  session.ask(ready);
  raytracer::sendMessage(session.worker, result(task, 1, "\x01\x02\x03"));
  session.ask(ready); // done

  const Report attempts = session.tasks()[0]["attempts"];
  REQUIRE(attempts.size() == 3);
  REQUIRE(attempts[0]["outcome"] == "failed");
  REQUIRE(attempts[1]["outcome"] == "rejected");
  REQUIRE(attempts[2]["outcome"] == "kept");
  REQUIRE(session.out.str().find("progress 1/1\n") != std::string::npos);
}

TEST_CASE("serveWorker reports a lost attempt when the worker leaves with it", "[net]") {
  Session session(1, 1);
  session.start();
  raytracer::receiveMessage(session.worker);
  session.ask(ready);

  const Report attempt = session.tasks()[0]["attempts"][0];

  REQUIRE(attempt["outcome"] == "lost");
  REQUIRE(attempt.contains("last_message_ms"));
  REQUIRE(session.job.take().has_value()); // The tile goes back to the job.
}

TEST_CASE("serveWorker returns once the job is stopped", "[net]") {
  Session session(1, 1);
  session.start();
  raytracer::receiveMessage(session.worker);

  session.job.stop();
  session.thread.join();

  REQUIRE_THROWS_AS(session.worker.read(1), raytracer::Disconnected);
}

TEST_CASE("serveWorker releases a tile when a worker stops sending complete messages", "[net]") {
  using namespace std::chrono;
  const bool partialFrame = GENERATE(false, true);
  Session session(1, 1);
  session.start(milliseconds(300));
  raytracer::receiveMessage(session.worker);
  const auto task = session.ask(ready);
  REQUIRE(task["type"] == "task");

  if (partialFrame) {
    session.worker.write(std::string("\x00\x00\x00\x20", 4)); // Length prefix only.
  }

  REQUIRE_THROWS_AS(session.worker.read(1, steady_clock::now() + seconds(3)),
                    raytracer::Disconnected);
  REQUIRE(session.tasks()[0]["attempts"][0]["outcome"] == "lost");
  const auto reassigned = session.job.take();
  REQUIRE(reassigned.has_value());
  CHECK(reassigned->id == task.at("id").get<std::string>());
}
