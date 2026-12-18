#include "net/worker_session.hpp"
#include "net/base64.hpp"

#include <chrono>
#include <optional>
#include <stdexcept>
#include <string>

namespace raytracer {
namespace {

Message taskMessage(const Tile &tile) {
  return {{"type", "task"}, {"id", tile.id},         {"x", tile.x},
          {"y", tile.y},     {"width", tile.width}, {"height", tile.height}};
}

// The pixels of a result that passes the format checks for its tile, or nothing.
std::optional<std::string> pixels(const Message &result, const Tile &tile) {
  if (!result.contains("width") || result["width"] != tile.width ||
      !result.contains("height") || result["height"] != tile.height ||
      !result.contains("pixels") || !result["pixels"].is_string()) {
    return std::nullopt;
  }
  try {
    std::string rgb = decodeBase64(result["pixels"].get_ref<const std::string &>());
    if (rgb.size() == static_cast<std::size_t>(tile.width) * tile.height * 3) {
      return rgb;
    }
  } catch (const std::runtime_error &) {
    // Not base64: the result fails the format checks.
  }
  return std::nullopt;
}

} // namespace

void serveWorker(Connection &connection, const std::string &workerId, RenderJob &job,
                 RunReport &report, const Message &scene) {
  std::optional<Tile> given;
  try {
    sendMessage(connection, scene);
    for (;;) {
      while (!connection.readable(std::chrono::milliseconds(100))) {
        if (job.over()) {
          return; // RFC 06: every connection closes when the run ends.
        }
      }
      const Message message = receiveMessage(connection);
      report.heard(workerId);
      const std::string type = message["type"];
      if (type == "ready") {
        // A worker that has a task outstanding asks for nothing: no answer.
        if (given) {
          continue;
        }
        given = job.take();
        if (given) {
          report.sent(workerId, *given);
          sendMessage(connection, taskMessage(*given));
        } else if (job.finished()) {
          sendMessage(connection, {{"type", "done"}});
          return;
        } else {
          sendMessage(connection, {{"type", "idle"}});
        }
      } else if (type == "result" || type == "task-error") {
        const std::string id = textField(message, "id");
        if (type == "task-error") {
          textField(message, "reason");
        }
        if (!given || id != given->id) {
          continue; // Not the task this worker has: nothing to place.
        }
        const auto rgb = type == "result" ? pixels(message, *given) : std::nullopt;
        std::string outcome = type == "result" ? "rejected" : "failed";
        if (rgb) {
          outcome = job.complete(*given, *rgb) ? "kept" : "late";
        } else {
          job.release(*given);
        }
        report.ended(workerId, *given, outcome);
        given.reset();
      } else {
        throw std::runtime_error("unknown message type \"" + type + "\"");
      }
    }
  } catch (...) {
    if (given) {
      job.release(*given);
      report.ended(workerId, *given, "lost");
    }
    throw;
  }
}

} // namespace raytracer
