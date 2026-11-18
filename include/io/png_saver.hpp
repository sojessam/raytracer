#pragma once

#include "io/image_saver.hpp"

#include <string>

namespace raytracer {

class PngSaver : public ImageSaver {
public:
  // Constructors
  explicit PngSaver(const std::string &filepath = "output.png");

  // Accessors
  const std::string &filepath() const;

  // ImageSaver implementation
  void save(const Image &image, const std::string &filepath) override;

  // Convenience overload using the default filepath
  void save(const Image &image);

private:
  std::string _filepath;
};

} // namespace raytracer
