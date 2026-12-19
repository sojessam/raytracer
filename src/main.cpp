#include "io/jpeg_saver.hpp"
#include "io/png_saver.hpp"
#include "io/scene_loader.hpp"
#include "net/controller.hpp"
#include "net/render_job.hpp"
#include "net/run_clock.hpp"
#include "net/run_report.hpp"
#include "net/scene_message.hpp"
#include "net/worker.hpp"
#include "net/worker_session.hpp"

#include <charconv>
#include <chrono>
#include <csignal>
#include <exception>
#include <filesystem>
#include <fstream>
#include <functional>
#include <iostream>
#include <memory>
#include <stdexcept>
#include <string>
#include <thread>
#include <utility>
#include <vector>

namespace {

using namespace raytracer;

const char *const usage = "Usage: raytracer [scene.json] [output.jpg|output.png]\n"
                          "       raytracer controller PORT scene.json\n"
                          "       raytracer worker HOST PORT GROUP LOGIN\n";

unsigned short port(const std::string &text) {
  unsigned short value = 0;
  const char *end = text.data() + text.size();
  const auto parsed = std::from_chars(text.data(), end, value);
  if (parsed.ec != std::errc{} || parsed.ptr != end || value == 0) {
    throw std::runtime_error("invalid port: " + text);
  }
  return value;
}

// The saver for the output's extension, checked before rendering.
std::unique_ptr<ImageSaver> saverFor(const std::filesystem::path &output) {
  const auto extension = output.extension();
  if (extension == ".png") {
    return std::make_unique<PngSaver>();
  }
  if (extension == ".jpg" || extension == ".jpeg") {
    return std::make_unique<JpegSaver>();
  }
  throw std::runtime_error("Output must use the .jpg, .jpeg or .png extension");
}

void save(ImageSaver &saver, const Image &image, const std::filesystem::path &output) {
  saver.save(image, output.string());
  std::cout << "Rendered " << image.width() << 'x' << image.height() << " pixels to "
            << output.string() << std::endl;
}

void render(const std::filesystem::path &scenePath, const std::filesystem::path &output) {
  const auto saver = saverFor(output);
  const SceneFile file = SceneLoader().load(scenePath);
  for (const auto &warning : file.warnings) {
    std::cerr << "warning: " << warning << '\n';
  }
  save(*saver, file.tracer.render(file.camera, file.scene, file.width, file.height), output);
}

// Set by SIGINT or SIGTERM: the run stops (RFC 06, 6.1).
volatile std::sig_atomic_t stopRequested = 0;
extern "C" void requestStop(int) { stopRequested = 1; }

// Writes a file under a temporary name, then renames it, so that nobody reads
// half of it (RFC 06, 6.2).
template <typename Write>
void writeThenRename(const std::filesystem::path &path, const Write &write) {
  std::filesystem::path temporary = path;
  temporary += ".tmp";
  write(temporary);
  std::filesystem::rename(temporary, path);
}

// Serves one worker, closes its connection, then reports why it left.
void session(WorkerConnection worker, RenderJob &job, RunReport &report, const Message &scene) {
  std::string reason = "error";
  try {
    serveWorker(worker.connection, worker.id, job, report, scene);
    reason = job.finished() ? "done" : "stopped";
  } catch (const Disconnected &) {
    reason = "disconnect";
  } catch (const ReadTimeout &) {
    reason = "timeout";
  } catch (const std::exception &error) {
    std::cerr << "Worker " << worker.id << " broke the protocol: " << error.what() << std::endl;
  }
  { const Connection closing = std::move(worker.connection); }
  report.left(worker.id, reason);
}

// Serves the workers that connect, one thread each, until every task is kept
// or the controller is stopped. Then closes every connection and cancels the
// attempts still open. No worker connected is no reason to stop.
void serve(Controller &controller, RenderJob &job, RunReport &report, const Message &scene) {
  std::vector<std::thread> sessions;
  while (!job.finished() && !stopRequested) {
    if (!controller.waiting(std::chrono::milliseconds(100))) {
      continue;
    }
    try {
      WorkerConnection worker = controller.accept();
      report.joined(worker.id, worker.group, worker.login);
      sessions.emplace_back(session, std::move(worker), std::ref(job), std::ref(report),
                            std::cref(scene));
    } catch (const std::exception &error) {
      std::cerr << "Refused a connection: " << error.what() << std::endl;
    }
  }
  job.stop();
  for (std::thread &running : sessions) {
    running.join();
  }
  report.end();
}

// Renders a scene with the workers that connect, and leaves its run folder
// under runs/ (RFC 06). Returns the exit status: 0 when the run is complete.
int control(unsigned short listenPort, const std::filesystem::path &scenePath) {
  Message scene;
  try {
    scene = sceneMessage(scenePath);
  } catch (const std::runtime_error &error) {
    std::cout << "error scene " << error.what() << std::endl; // Not a run: no folder.
    return 1;
  }
  const RunClock clock;
  const SceneFile file = readSceneMessage(scene);
  RenderJob job(file.width, file.height);
  RunReport report(std::cout, clock, sceneReport(scenePath, scene, file.width, file.height),
                   job.tiles());

  long long loadMs = 0;
  if (const auto size = scene.dump().size(); size > maxMessageSize) {
    loadMs = clock.ms();
    std::cerr << "Stopped: the scene message is " << size << " bytes, over the 64 MiB limit"
              << std::endl;
  } else {
    Controller controller(listenPort);
    loadMs = clock.ms();
    std::cout << "Waiting for workers on port " << controller.port() << std::endl;
    serve(controller, job, report, scene);
  }
  const long long renderMs = clock.ms() - loadMs;

  const std::filesystem::path folder = createRunFolder(".", clock);
  long long saveMs = 0;
  if (job.finished()) {
    writeThenRename(folder / "image.png", [&job](const std::filesystem::path &path) {
      PngSaver().save(job.image(), path.string());
    });
    saveMs = clock.ms() - loadMs - renderMs;
  }
  const Report json = report.json(loadMs, renderMs, saveMs);
  writeThenRename(folder / "report.json", [&json](const std::filesystem::path &path) {
    std::ofstream out(path);
    out << json.dump(2) << '\n';
    if (!out) {
      throw std::runtime_error("cannot write " + path.string());
    }
  });
  report.summary(json, folder);
  return job.finished() ? 0 : 1;
}

} // namespace

int main(int argc, char **argv) {
  const std::vector<std::string> args(argv + 1, argv + argc);
  try {
    if (!args.empty() && args[0] == "controller" && args.size() == 3) {
      std::signal(SIGINT, requestStop);
      std::signal(SIGTERM, requestStop);
      return control(port(args[1]), args[2]);
    }
    if (!args.empty() && args[0] == "worker" && args.size() == 5) {
      Worker(args[1], port(args[2]), args[3], args[4]).run();
    }
    if (args.size() > 2 || (!args.empty() && (args[0] == "controller" || args[0] == "worker"))) {
      std::cerr << usage;
      return 1;
    }
    render(args.size() > 0 ? args[0] : "assets/demo.json",
           args.size() > 1 ? args[1] : "image.jpg");
    return 0;
  } catch (const std::exception &error) {
    std::cerr << error.what() << '\n';
    return 1;
  }
}
