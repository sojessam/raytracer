#include "net/base64.hpp"
#include "net/run_report.hpp"

#include <catch2/catch_test_macros.hpp>

#include <filesystem>
#include <sstream>
#include <string>

using raytracer::Report;
using raytracer::RunClock;
using raytracer::RunReport;
using raytracer::Tile;

namespace {

const Tile left{"t-0001", 0, 0, 64, 64};
const Tile right{"t-0002", 64, 0, 64, 64};

struct Run {
  RunClock clock;
  std::ostringstream out;
  RunReport report{out, clock, Report{{"file", "two-tiles.json"}}, {left, right}};
};

} // namespace

TEST_CASE("RunReport prints join, progress and left as they happen", "[net]") {
  Run run;

  run.report.joined("1", "ray ban", "alice");
  run.report.sent("1", left);
  run.report.ended("1", left, "kept");
  run.report.left("1", "disconnect");

  REQUIRE(run.out.str() == "join 1 \"ray ban\" \"alice\"\nprogress 1/2\nleft 1 disconnect\n");
}

TEST_CASE("RunReport writes every field of a complete run", "[net]") {
  Run run;
  run.report.joined("1", "rayban", "alice");
  run.report.joined("2", "rayban", "bob");
  run.report.sent("1", left);
  run.report.sent("2", right);
  run.report.ended("2", right, "lost");
  run.report.left("2", "disconnect");
  run.report.ended("1", left, "kept");
  run.report.sent("1", right);
  run.report.ended("1", right, "kept");
  run.report.left("1", "done");

  const Report report = run.report.json(400, 7000, 600);

  REQUIRE(report["schema_version"] == "1.0");
  REQUIRE(report["status"] == "success");
  REQUIRE(report["duration_ms"] == 8000);
  REQUIRE(report["scene"]["file"] == "two-tiles.json");
  REQUIRE(report["workers"][0]["kept_count"] == 2);
  REQUIRE(report["workers"][1]["left_reason"] == "disconnect");
  REQUIRE(report["tasks"][1]["id"] == "t-0002");
  const Report attempts = report["tasks"][1]["attempts"];
  REQUIRE(attempts[0]["worker_id"] == "2");
  REQUIRE(attempts[0]["outcome"] == "lost");
  REQUIRE(attempts[0].contains("last_message_ms"));
  REQUIRE_FALSE(attempts[1].contains("last_message_ms"));
  REQUIRE(report["totals"] == Report{{"workers", 2}, {"tasks", 2}, {"attempts", 3},
                                     {"kept", 2}, {"rejected", 0}, {"failed", 0},
                                     {"lost", 1}, {"late", 0}, {"cancelled", 0}});
}

TEST_CASE("RunReport cancels open attempts when the run ends, and fails", "[net]") {
  Run run;
  run.report.joined("1", "rayban", "alice");
  run.report.sent("1", left);

  run.report.end();
  run.report.ended("1", left, "lost"); // Too late: it is already cancelled.

  const Report report = run.report.json(0, 0, 0);
  REQUIRE(report["status"] == "failed");
  REQUIRE(report["tasks"][0]["attempts"][0]["outcome"] == "cancelled");
  REQUIRE(report["tasks"][1]["attempts"].empty());
}

TEST_CASE("RunReport prints the three summary lines from the report", "[net]") {
  Run run;
  const Report report = run.report.json(1, 2, 3);

  run.report.summary(report, "runs/20261208T140000Z");

  REQUIRE(run.out.str() ==
          "summary status=failed duration_ms=6 load_ms=1 render_ms=2 save_ms=3\n"
          "summary workers=0 tasks=2 attempts=0 kept=0 rejected=0 failed=0 lost=0 late=0 "
          "cancelled=0\n"
          "summary folder=runs/20261208T140000Z\n");
}

TEST_CASE("sceneReport hashes the raw bytes of the scene and its models", "[net]") {
  const raytracer::Message message = {
      {"type", "scene"},
      {"scene", raytracer::encodeBase64("abc")},
      {"files", {{{"path", "models/monkey.obj"}, {"bytes", ""}}}}};

  const Report scene = raytracer::sceneReport("scenes/set.json", message, 128, 64);

  REQUIRE(scene == Report{{"file", "scenes/set.json"},
                          {"sha256", "ba7816bf8f01cfea414140de5dae2223b00361a396177a9cb410ff61f20015ad"},
                          {"width", 128},
                          {"height", 64},
                          {"files", {{{"path", "models/monkey.obj"},
                                      {"sha256", "e3b0c44298fc1c149afbf4c8996fb92427ae41e4649b934ca495991b7852b855"}}}}});
}

TEST_CASE("createRunFolder appends -2 when the folder exists", "[net]") {
  const auto root = std::filesystem::temp_directory_path() / "raytracer-run-folder-test";
  std::filesystem::remove_all(root);
  const RunClock clock;

  const auto first = raytracer::createRunFolder(root, clock);
  const auto second = raytracer::createRunFolder(root, clock);

  REQUIRE(first.generic_string() == "runs/" + clock.startedAt("%Y%m%dT%H%M%SZ"));
  REQUIRE(second.generic_string() == first.generic_string() + "-2");
  REQUIRE(std::filesystem::is_directory(root / second));
  std::filesystem::remove_all(root);
}
