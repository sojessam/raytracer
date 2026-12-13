#include "net/worker.hpp"
#include "net/base64.hpp"
#include "net/message.hpp"
#include "net/scene_message.hpp"
#include "math/ray.hpp"
#include "render/colour.hpp"

#include <chrono>
#include <cstdint>
#include <exception>
#include <iostream>
#include <optional>
#include <stdexcept>
#include <thread>
#include <utility>

namespace raytracer {
namespace {

using namespace std::chrono_literals;

Message taskError(const std::string &id, const std::string &reason) {
  return {{"type", "task-error"}, {"id", id}, {"reason", reason}};
}

// A field of a task: a whole number of pixels, or nothing.
std::optional<std::uint64_t> pixelCount(const Message &task, const char *key) {
  const auto field = task.find(key);
  if (field == task.end() || !field->is_number_unsigned()) {
    return std::nullopt;
  }
  return field->get<std::uint64_t>();
}

// The answer to a task: its pixels in RGB bytes (RFC 02), counted in the whole
// image, or task-error when the rectangle isn't inside the image.
Message render(const SceneFile &file, const Message &task) {
  const std::string id = textField(task, "id");
  const auto x = pixelCount(task, "x");
  const auto y = pixelCount(task, "y");
  const auto width = pixelCount(task, "width");
  const auto height = pixelCount(task, "height");
  if (!x || !y || !width || !height || *width == 0 || *height == 0 ||
      *x + *width > file.width || *y + *height > file.height) {
    return taskError(id, "the rectangle is not inside the image");
  }

  std::string rgb;
  rgb.reserve(*width * *height * 3);
  for (auto row = *y; row < *y + *height; ++row) {
    for (auto column = *x; column < *x + *width; ++column) {
      const Ray ray = file.camera.rayThroughPixel(static_cast<int>(column), static_cast<int>(row),
                                                  static_cast<int>(file.width),
                                                  static_cast<int>(file.height));
      const Colour colour = file.tracer.trace(ray, file.scene);
      for (const double component : {colour.r(), colour.g(), colour.b()}) {
        rgb += static_cast<char>(toByte(component));
      }
    }
  }
  return {{"type", "result"}, {"id", id}, {"width", *width}, {"height", *height},
          {"pixels", encodeBase64(rgb)}};
}

} // namespace

Worker::Worker(std::string host, unsigned short port, std::string group,
               std::string login)
    : _host(std::move(host)), _port(port), _group(std::move(group)),
      _login(std::move(login)) {
  if (_group.empty() || _login.empty()) {
    throw std::invalid_argument("Worker group and login must not be empty");
  }
}

void Worker::run() const {
  for (;;) {
    try {
      Connection connection = Connection::to(_host, _port);
      std::cout << "Welcomed as worker " << join(connection) << std::endl;
      serve(connection);
      std::cout << "Render done" << std::endl;
    } catch (const std::exception &error) {
      std::cerr << "Connection ended: " << error.what()
                << ". Connecting again in 1 s" << std::endl;
    }
    std::this_thread::sleep_for(std::chrono::seconds(1));
  }
}

std::string Worker::join(Connection &connection) const {
  sendMessage(connection, {{"type", "hello"},
                           {"version", protocolVersion},
                           {"group", _group},
                           {"login", _login}});
  const Message answer = receiveMessage(connection);
  const std::string type = answer["type"];
  if (type == "welcome") {
    return textField(answer, "id");
  }
  if (type == "error") {
    throw std::runtime_error("refused by the controller: " + textField(answer, "reason"));
  }
  throw std::runtime_error("unknown message type \"" + type + "\" instead of welcome");
}

void Worker::serve(Connection &connection) const {
  const Message scene = receiveMessage(connection);
  if (scene["type"] != "scene") {
    throw std::runtime_error("expected scene, not " + scene["type"].dump());
  }
  const SceneFile file = readSceneMessage(scene);

  // Whether a ready waits for its answer. A task that comes unasked arrived
  // while the worker was rendering: it is busy.
  bool asked = false;
  for (;;) {
    if (!asked && !connection.readable(0ms)) {
      sendMessage(connection, {{"type", "ready"}});
      asked = true;
    }
    if (asked && !connection.readable(1s)) {
      asked = false; // No answer within 1 s: ask again.
      continue;
    }
    const Message message = receiveMessage(connection);
    const std::string type = message["type"];
    if (type == "task") {
      sendMessage(connection, asked ? render(file, message)
                                    : taskError(textField(message, "id"), "busy"));
      asked = false;
    } else if (type == "idle") {
      if (asked) {
        asked = false;
        std::this_thread::sleep_for(200ms);
      }
    } else if (type == "done") {
      return;
    } else {
      throw std::runtime_error("unknown message type \"" + type + "\"");
    }
  }
}

} // namespace raytracer
