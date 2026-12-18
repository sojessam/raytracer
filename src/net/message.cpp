#include "net/message.hpp"

#include <cstdint>
#include <stdexcept>

namespace raytracer {

void sendMessage(Connection &connection, const Message &message) {
  const std::string json = message.dump();
  if (json.size() > maxMessageSize) {
    throw std::runtime_error("message of " + std::to_string(json.size()) +
                             " bytes is over the 64 MiB limit");
  }
  const auto size = static_cast<std::uint32_t>(json.size());
  const char length[] = {static_cast<char>(size >> 24), static_cast<char>(size >> 16),
                         static_cast<char>(size >> 8), static_cast<char>(size)};
  connection.write(std::string(length, sizeof length) + json);
}

Message receiveMessage(Connection &connection, Deadline deadline) {
  std::size_t size = 0;
  for (const unsigned char byte : connection.read(4, deadline)) {
    size = (size << 8) | byte;
  }
  if (size == 0 || size > maxMessageSize) {
    throw std::runtime_error("invalid message length " + std::to_string(size));
  }
  // Without exceptions, bytes that aren't JSON (or UTF-8) give a discarded value.
  Message message = Message::parse(connection.read(size, deadline), nullptr, false);
  if (!message.is_object() || !message.contains("type") || !message["type"].is_string()) {
    throw std::runtime_error("not a message: a JSON object with a string type");
  }
  return message;
}

std::string textField(const Message &message, const std::string &key) {
  const auto field = message.find(key);
  if (field == message.end() || !field->is_string() ||
      field->get_ref<const std::string &>().empty()) {
    throw std::runtime_error(key + " must be a non-empty string");
  }
  return field->get<std::string>();
}

} // namespace raytracer
