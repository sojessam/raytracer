#include "net/run_report.hpp"
#include "net/base64.hpp"
#include "net/sha256.hpp"

#include <algorithm>
#include <map>
#include <stdexcept>
#include <utility>

namespace raytracer {

RunReport::RunReport(std::ostream &out, const RunClock &clock, Report scene,
                     std::vector<Tile> tiles)
    : _out(out), _clock(clock), _scene(std::move(scene)), _tiles(std::move(tiles)),
      _attempts(_tiles.size()) {}

void RunReport::joined(const std::string &id, const std::string &group,
                       const std::string &login) {
  const std::lock_guard lock(_mutex);
  const long long now = _clock.ms();
  _workers.push_back({id, group, login, now, now, 0, ""});
  // Names are JSON strings: part 03 lets them hold a space.
  _out << "join " << id << ' ' << Report(group).dump() << ' ' << Report(login).dump()
       << std::endl;
}

void RunReport::heard(const std::string &workerId) {
  const std::lock_guard lock(_mutex);
  worker(workerId).lastMessageMs = _clock.ms();
}

void RunReport::left(const std::string &workerId, const std::string &reason) {
  const std::lock_guard lock(_mutex);
  Worker &left = worker(workerId);
  left.leftMs = _clock.ms();
  left.leftReason = reason;
  _out << "left " << workerId << ' ' << reason << std::endl;
}

void RunReport::sent(const std::string &workerId, const Tile &tile) {
  const std::lock_guard lock(_mutex);
  attempts(tile).push_back({workerId, _clock.ms(), 0, "", std::nullopt});
}

void RunReport::ended(const std::string &workerId, const Tile &tile,
                      const std::string &outcome) {
  const std::lock_guard lock(_mutex);
  auto &tried = attempts(tile);
  const auto open = std::find_if(tried.rbegin(), tried.rend(), [&](const Attempt &attempt) {
    return attempt.workerId == workerId && attempt.outcome.empty();
  });
  if (open == tried.rend()) {
    return; // Already ended, for example cancelled when the run ended.
  }
  open->endedMs = _clock.ms();
  open->outcome = outcome;
  if (outcome == "lost") {
    open->lastMessageMs = worker(workerId).lastMessageMs;
  }
  if (outcome == "kept") {
    _out << "progress " << ++_kept << '/' << _tiles.size() << std::endl;
  }
}

void RunReport::end() {
  const std::lock_guard lock(_mutex);
  for (auto &tried : _attempts) {
    for (Attempt &attempt : tried) {
      if (attempt.outcome.empty()) {
        attempt.endedMs = _clock.ms();
        attempt.outcome = "cancelled";
      }
    }
  }
}

Report RunReport::json(long long loadMs, long long renderMs, long long saveMs) const {
  const std::lock_guard lock(_mutex);
  std::map<std::string, std::size_t> outcomes; // How many attempts have each outcome.
  std::map<std::string, std::size_t> keptBy;   // How many kept attempts each worker has.
  std::size_t attemptCount = 0;

  Report tasks = Report::array();
  for (std::size_t i = 0; i < _tiles.size(); ++i) {
    const Tile &tile = _tiles[i];
    Report attempts = Report::array();
    for (const Attempt &attempt : _attempts[i]) {
      Report entry = {{"worker_id", attempt.workerId},
                      {"sent_ms", attempt.sentMs},
                      {"ended_ms", attempt.endedMs},
                      {"outcome", attempt.outcome}};
      if (attempt.lastMessageMs) {
        entry["last_message_ms"] = *attempt.lastMessageMs;
      }
      attempts.push_back(entry);
      ++attemptCount;
      ++outcomes[attempt.outcome];
      if (attempt.outcome == "kept") {
        ++keptBy[attempt.workerId];
      }
    }
    tasks.push_back({{"id", tile.id}, {"x", tile.x}, {"y", tile.y}, {"width", tile.width},
                     {"height", tile.height}, {"attempts", attempts}});
  }

  Report workers = Report::array();
  for (const Worker &worker : _workers) {
    workers.push_back({{"id", worker.id},
                       {"group", worker.group},
                       {"login", worker.login},
                       {"joined_ms", worker.joinedMs},
                       {"left_ms", worker.leftMs},
                       {"left_reason", worker.leftReason},
                       {"kept_count", keptBy[worker.id]}});
  }

  Report totals = {
      {"workers", _workers.size()}, {"tasks", _tiles.size()}, {"attempts", attemptCount}};
  for (const char *outcome : {"kept", "rejected", "failed", "lost", "late", "cancelled"}) {
    totals[outcome] = outcomes[outcome];
  }

  return {{"schema_version", "1.0"},
          {"status", _kept == _tiles.size() ? "success" : "failed"},
          {"started_at", _clock.startedAt("%Y-%m-%dT%H:%M:%SZ")},
          {"load_ms", loadMs},
          {"render_ms", renderMs},
          {"save_ms", saveMs},
          {"duration_ms", loadMs + renderMs + saveMs},
#ifdef NDEBUG
          {"build", "release"},
#else
          {"build", "debug"},
#endif
          {"scene", _scene},
          {"workers", workers},
          {"tasks", tasks},
          {"totals", totals}};
}

void RunReport::summary(const Report &report, const std::filesystem::path &folder) {
  const std::lock_guard lock(_mutex);
  _out << "summary status=" << report["status"].get<std::string>();
  for (const char *phase : {"duration_ms", "load_ms", "render_ms", "save_ms"}) {
    _out << ' ' << phase << '=' << report[phase];
  }
  _out << "\nsummary";
  for (const auto &[name, count] : report["totals"].items()) {
    _out << ' ' << name << '=' << count;
  }
  _out << "\nsummary folder=" << folder.generic_string() << std::endl;
}

RunReport::Worker &RunReport::worker(const std::string &id) {
  const auto found = std::find_if(_workers.begin(), _workers.end(),
                                  [&id](const Worker &worker) { return worker.id == id; });
  if (found == _workers.end()) {
    throw std::invalid_argument("RunReport has no worker " + id);
  }
  return *found;
}

std::vector<RunReport::Attempt> &RunReport::attempts(const Tile &tile) {
  const auto found = std::find_if(_tiles.begin(), _tiles.end(),
                                  [&tile](const Tile &own) { return own.id == tile.id; });
  if (found == _tiles.end()) {
    throw std::invalid_argument("RunReport has no tile " + tile.id);
  }
  return _attempts[static_cast<std::size_t>(found - _tiles.begin())];
}

Report sceneReport(const std::filesystem::path &scenePath, const Message &sceneMessage,
                   unsigned int width, unsigned int height) {
  Report files = Report::array();
  for (const Message &file : sceneMessage["files"]) {
    files.push_back({{"path", file["path"]},
                     {"sha256", sha256(decodeBase64(file["bytes"].get<std::string>()))}});
  }
  return {{"file", scenePath.generic_string()},
          {"sha256", sha256(decodeBase64(sceneMessage["scene"].get<std::string>()))},
          {"width", width},
          {"height", height},
          {"files", files}};
}

std::filesystem::path createRunFolder(const std::filesystem::path &root, const RunClock &clock) {
  const std::string name = "runs/" + clock.startedAt("%Y%m%dT%H%M%SZ");
  std::filesystem::create_directories(root / "runs");
  std::filesystem::path folder = name;
  for (int n = 2; !std::filesystem::create_directory(root / folder); ++n) {
    folder = name + "-" + std::to_string(n);
  }
  return folder;
}

} // namespace raytracer
