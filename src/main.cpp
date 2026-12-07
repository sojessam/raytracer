#include "io/jpeg_saver.hpp"
#include "io/png_saver.hpp"
#include "io/scene_loader.hpp"
#include "render/ray_tracer.hpp"

#include <exception>
#include <filesystem>
#include <iostream>

int main(int argc, char **argv) {
  using namespace raytracer;

  if (argc > 3) {
    std::cerr << "Usage: raytracer [scene.json] [output.jpg|output.png]\n";
    return 1;
  }
  const std::filesystem::path scenePath = argc > 1 ? argv[1] : "assets/scenes/demo.json";
  const std::filesystem::path output = argc > 2 ? argv[2] : "image.jpg";
  const auto extension = output.extension();
  if (extension != ".jpg" && extension != ".jpeg" && extension != ".png") {
    std::cerr << "Output must use the .jpg, .jpeg or .png extension\n";
    return 1;
  }

  try {
    const SceneFile file = SceneLoader().load(scenePath);
    const RayTracer tracer(file.background, file.reflections);
    const Image image = tracer.render(file.camera, file.scene, file.width, file.height);

    if (extension == ".png") {
      PngSaver().save(image, output.string());
    } else {
      JpegSaver().save(image, output.string());
    }
    std::cout << "Rendered " << image.width() << 'x' << image.height()
              << " pixels and " << file.triangleCount << " mesh triangles to "
              << output.string() << '\n';
  } catch (const std::exception &error) {
    std::cerr << error.what() << '\n';
    return 1;
  }
  return 0;
}
