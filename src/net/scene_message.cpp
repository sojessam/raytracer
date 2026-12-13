#include "net/scene_message.hpp"
#include "io/read_file.hpp"
#include "net/base64.hpp"

#include <map>
#include <sstream>
#include <stdexcept>
#include <string>

namespace raytracer {
namespace {

// The decoded bytes of a base64 field, which may be empty.
std::string bytesField(const Message &message, const std::string &key) {
  const auto field = message.find(key);
  if (field == message.end() || !field->is_string()) {
    throw std::runtime_error(key + " must be a base64 string");
  }
  return decodeBase64(field->get_ref<const std::string &>());
}

} // namespace

Message sceneMessage(const std::filesystem::path &scenePath) {
  Message files = Message::array();
  std::map<std::string, std::string> models;
  const std::string scene = readFile(scenePath);
  try {
    std::istringstream input(scene);
    SceneLoader().read(input, [&](const std::string &obj) {
      if (!models.contains(obj)) {
        models[obj] = readFile(scenePath.parent_path() / obj);
        files.push_back({{"path", obj}, {"bytes", encodeBase64(models[obj])}});
      }
      return models[obj];
    });
  } catch (const std::runtime_error &error) {
    throw std::runtime_error(scenePath.string() + ": " + error.what());
  }

  Message message = {{"type", "scene"}, {"scene", encodeBase64(scene)}, {"files", files}};
  if (const auto size = message.dump().size(); size > maxMessageSize) {
    throw std::runtime_error("the scene message is " + std::to_string(size) +
                             " bytes, over the 64 MiB limit");
  }
  return message;
}

SceneFile readSceneMessage(const Message &message) {
  const auto files = message.find("files");
  if (files == message.end() || !files->is_array()) {
    throw std::runtime_error("files must be an array");
  }
  std::map<std::string, std::string> models;
  for (const Message &file : *files) {
    models[textField(file, "path")] = bytesField(file, "bytes");
  }

  std::istringstream scene(bytesField(message, "scene"));
  return SceneLoader().read(scene, [&models](const std::string &obj) {
    const auto model = models.find(obj);
    if (model == models.end()) {
      throw std::runtime_error("the scene message has no file " + obj);
    }
    return model->second;
  });
}

} // namespace raytracer
