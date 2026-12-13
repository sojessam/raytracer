#include "net/worker.hpp"
#include "net/message.hpp"

#include <chrono>
#include <exception>
#include <iostream>
#include <stdexcept>
#include <thread>
#include <utility>

namespace raytracer {

Worker::Worker(std::string host, unsigned short port, std::string group,
               std::string login)
    : _host(std::move(host)), _port(port), _group(std::move(group)),
      _login(std::move(login)) {
  if (_group.empty() || _login.empty()) {
    throw std::invalid_argument("Worker group and login must not be empty");
  }
}

void Worker::run() const {
  for (;;) {
    try {
      Connection connection = Connection::to(_host, _port);
      std::cout << "Welcomed as worker " << join(connection) << std::endl;
      // Parts 04 and 05 define the next messages: until then, any is unknown.
      const Message message = receiveMessage(connection);
      throw std::runtime_error("unknown message type " + message["type"].dump());
    } catch (const std::exception &error) {
      std::cerr << "Connection ended: " << error.what()
                << ". Connecting again in 1 s" << std::endl;
    }
    std::this_thread::sleep_for(std::chrono::seconds(1));
  }
}

std::string Worker::join(Connection &connection) const {
  sendMessage(connection, {{"type", "hello"},
                           {"version", protocolVersion},
                           {"group", _group},
                           {"login", _login}});
  const Message answer = receiveMessage(connection);
  const std::string type = answer["type"];
  if (type == "welcome") {
    return textField(answer, "id");
  }
  if (type == "error") {
    throw std::runtime_error("refused by the controller: " + textField(answer, "reason"));
  }
  throw std::runtime_error("unknown message type \"" + type + "\" instead of welcome");
}

} // namespace raytracer
