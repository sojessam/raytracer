#include "io/jpeg_saver.hpp"
#include "io/png_saver.hpp"
#include "io/scene_loader.hpp"
#include "net/controller.hpp"
#include "net/worker.hpp"

#include <charconv>
#include <exception>
#include <filesystem>
#include <iostream>
#include <stdexcept>
#include <string>
#include <vector>

namespace {

using namespace raytracer;

const char *const usage = "Usage: raytracer [scene.json] [output.jpg|output.png]\n"
                          "       raytracer controller PORT\n"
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

int render(const std::filesystem::path &scenePath, const std::filesystem::path &output) {
  const auto extension = output.extension();
  if (extension != ".jpg" && extension != ".jpeg" && extension != ".png") {
    std::cerr << "Output must use the .jpg, .jpeg or .png extension\n";
    return 1;
  }

  const SceneFile file = SceneLoader().load(scenePath);
  for (const auto &warning : file.warnings) {
    std::cerr << "warning: " << warning << '\n';
  }
  const Image image = file.tracer.render(file.camera, file.scene, file.width, file.height);

  if (extension == ".png") {
    PngSaver().save(image, output.string());
  } else {
    JpegSaver().save(image, output.string());
  }
  std::cout << "Rendered " << image.width() << 'x' << image.height() << " pixels to "
            << output.string() << '\n';
  return 0;
}

// Welcomes workers and keeps their connections open, until stopped.
[[noreturn]] void control(unsigned short listenPort) {
  Controller controller(listenPort);
  std::vector<WorkerConnection> workers;
  std::cout << "Waiting for workers on port " << controller.port() << std::endl;
  for (;;) {
    try {
      workers.push_back(controller.accept());
      const WorkerConnection &worker = workers.back();
      std::cout << "Worker " << worker.id << " joined: " << worker.login << " ("
                << worker.group << ")" << std::endl;
    } catch (const std::exception &error) {
      std::cerr << "Refused a connection: " << error.what() << std::endl;
    }
  }
}

} // namespace

int main(int argc, char **argv) {
  const std::vector<std::string> args(argv + 1, argv + argc);
  try {
    if (!args.empty() && args[0] == "controller" && args.size() == 2) {
      control(port(args[1]));
    }
    if (!args.empty() && args[0] == "worker" && args.size() == 5) {
      Worker(args[1], port(args[2]), args[3], args[4]).run();
    }
    if (args.size() > 2 || (!args.empty() && (args[0] == "controller" || args[0] == "worker"))) {
      std::cerr << usage;
      return 1;
    }
    return render(args.size() > 0 ? args[0] : "assets/demo.json",
                  args.size() > 1 ? args[1] : "image.jpg");
  } catch (const std::exception &error) {
    std::cerr << error.what() << '\n';
    return 1;
  }
}
