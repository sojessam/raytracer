#include "io/jpeg_saver.hpp"
#include "io/png_saver.hpp"
#include "io/scene_loader.hpp"
#include "net/controller.hpp"
#include "net/render_job.hpp"
#include "net/scene_message.hpp"
#include "net/worker.hpp"
#include "net/worker_session.hpp"

#include <charconv>
#include <chrono>
#include <exception>
#include <filesystem>
#include <iostream>
#include <memory>
#include <stdexcept>
#include <string>
#include <thread>
#include <vector>

namespace {

using namespace raytracer;

const char *const usage = "Usage: raytracer [scene.json] [output.jpg|output.png]\n"
                          "       raytracer controller PORT scene.json output.jpg|output.png\n"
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

// Renders a scene with the workers that connect, one thread each (RFC 04).
void control(unsigned short listenPort, const std::filesystem::path &scenePath,
             const std::filesystem::path &output) {
  const auto saver = saverFor(output);
  // The scene is checked, and its message measured, before any worker comes.
  const Message scene = sceneMessage(scenePath);
  const SceneFile file = readSceneMessage(scene);
  RenderJob job(file.width, file.height);

  Controller controller(listenPort);
  std::cout << "Waiting for workers on port " << controller.port() << std::endl;
  std::vector<std::thread> sessions;
  while (!job.finished()) {
    if (!controller.waiting(std::chrono::milliseconds(100))) {
      continue;
    }
    try {
      sessions.emplace_back([&job, &scene, worker = controller.accept()]() mutable {
        std::cout << "Worker " << worker.id << " joined: " << worker.login << " ("
                  << worker.group << ")" << std::endl;
        try {
          serveWorker(worker.connection, job, scene);
        } catch (const std::exception &error) {
          std::cerr << "Worker " << worker.id << " left: " << error.what() << std::endl;
        }
      });
    } catch (const std::exception &error) {
      std::cerr << "Refused a connection: " << error.what() << std::endl;
    }
  }
  save(*saver, job.image(), output);
  // Workers still connected get `done` at their next ready.
  for (std::thread &session : sessions) {
    session.join();
  }
}

} // namespace

int main(int argc, char **argv) {
  const std::vector<std::string> args(argv + 1, argv + argc);
  try {
    if (!args.empty() && args[0] == "controller" && args.size() == 4) {
      control(port(args[1]), args[2], args[3]);
      return 0;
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
