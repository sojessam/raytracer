#pragma once

#include "net/connection.hpp"

#include <nlohmann/json.hpp>

#include <cstddef>
#include <string>

namespace raytracer {

// A message is one JSON object with a string field `type` (RFC 03).
using Message = nlohmann::json;

constexpr int protocolVersion = 1;
constexpr std::size_t maxMessageSize = 64 * 1024 * 1024; // 64 MiB of JSON

// Sends a 4-byte big-endian length, then the message's JSON.
// Throws std::runtime_error if the JSON is over maxMessageSize.
void sendMessage(Connection &connection, const Message &message);

// Receives one message. Throws std::runtime_error on a length of 0 or over
// maxMessageSize, or on bytes that aren't a message: the caller then closes
// the connection.
Message receiveMessage(Connection &connection, Deadline deadline = std::nullopt);

// The field `key` of a message, which must be a non-empty string.
std::string textField(const Message &message, const std::string &key);

} // namespace raytracer
