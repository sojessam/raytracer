#pragma once

#include "net/message.hpp"
#include "net/render_job.hpp"
#include "net/run_clock.hpp"

#include <filesystem>
#include <mutex>
#include <optional>
#include <ostream>
#include <string>
#include <vector>

namespace raytracer {

// A report keeps its fields in the order RFC 06 lists them.
using Report = nlohmann::ordered_json;

// What a run leaves (RFC 06): a line on `out` for each event, as it happens,
// and the `report.json` object at the end. Every session shares it: each
// method may be called from any thread. Times come from the run's clock.
class RunReport {
public:
  RunReport(std::ostream &out, const RunClock &clock, Report scene, std::vector<Tile> tiles);

  // `join`: the controller sent welcome.
  void joined(const std::string &id, const std::string &group, const std::string &login);
  // A complete message arrived from that worker.
  void heard(const std::string &workerId);
  // `left`: the worker's connection is closed. `reason` is a left_reason.
  void left(const std::string &workerId, const std::string &reason);

  // A task was sent: a new attempt, open until it ends.
  void sent(const std::string &workerId, const Tile &tile);
  // Ends the worker's open attempt at that tile, if there is one: kept,
  // rejected, failed, lost or late. A kept attempt prints `progress`.
  void ended(const std::string &workerId, const Tile &tile, const std::string &outcome);
  // The run ended: every attempt still open is cancelled.
  void end();

  // The report: `success` when every task is kept, `failed` otherwise.
  Report json(long long loadMs, long long renderMs, long long saveMs) const;
  // The three `summary` lines of a report written in `folder`.
  void summary(const Report &report, const std::filesystem::path &folder);

private:
  struct Attempt {
    std::string workerId;
    long long sentMs;
    long long endedMs = 0;
    std::string outcome; // Empty while open.
    std::optional<long long> lastMessageMs;
  };
  struct Worker {
    std::string id;
    std::string group;
    std::string login;
    long long joinedMs;
    long long lastMessageMs;
    long long leftMs = 0;
    std::string leftReason;
  };

  Worker &worker(const std::string &id);
  std::vector<Attempt> &attempts(const Tile &tile);

  mutable std::mutex _mutex;
  std::ostream &_out;
  const RunClock &_clock;
  Report _scene;
  std::vector<Tile> _tiles;
  std::vector<std::vector<Attempt>> _attempts; // One list per tile.
  std::vector<Worker> _workers;
  std::size_t _kept = 0;
};

// The report's `scene`: the path given to the controller, then the SHA-256 of
// the raw bytes of the scene file and of each model its `scene` message carries.
Report sceneReport(const std::filesystem::path &scenePath, const Message &sceneMessage,
                   unsigned int width, unsigned int height);

// Creates root/runs/<started_at as YYYYMMDDTHHMMSSZ>, or that name with -2,
// -3… when it exists, and returns it relative to root.
std::filesystem::path createRunFolder(const std::filesystem::path &root, const RunClock &clock);

} // namespace raytracer
