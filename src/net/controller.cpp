#include "net/controller.hpp"
#include "net/message.hpp"

#include <stdexcept>
#include <utility>

namespace raytracer {

Controller::Controller(unsigned short port, std::chrono::milliseconds helloTimeout)
    : _listener(port), _helloTimeout(helloTimeout) {}

unsigned short Controller::port() const { return _listener.port(); }

bool Controller::waiting(std::chrono::milliseconds timeout) const {
  return _listener.waiting(timeout);
}

WorkerConnection Controller::accept() {
  Connection connection = _listener.accept();
  const std::string id = std::to_string(++_accepted);
  try {
    const Message hello =
        receiveMessage(connection, std::chrono::steady_clock::now() + _helloTimeout);
    if (hello["type"] != "hello") {
      throw std::runtime_error("expected hello, not " + hello["type"].dump());
    }
    const auto version = hello.find("version");
    if (version == hello.end() || !version->is_number_integer() ||
        *version != protocolVersion) {
      throw std::runtime_error("unsupported version " +
                               (version == hello.end() ? "(none)" : version->dump()));
    }
    WorkerConnection worker{id, textField(hello, "group"), textField(hello, "login"),
                            std::move(connection)};
    sendMessage(worker.connection, {{"type", "welcome"}, {"id", id}});
    return worker;
  } catch (const std::runtime_error &error) {
    try {
      sendMessage(connection, {{"type", "error"}, {"reason", error.what()}});
    } catch (const std::runtime_error &) {
      // The worker may already be gone: closing is all that is left.
    }
    throw;
  }
}

} // namespace raytracer
