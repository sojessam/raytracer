# 16. Connect workers to the controller as RFC 03 says

## Context

The class [RFC 03](https://github.com/glassworks/raytracer-rfc/blob/main/rfc/03-connection.md) defines how a worker connects to the controller: TCP, messages framed by a 4-byte big-endian length followed by a JSON object, `hello`, then `welcome` or `error`, and reconnection. Parts 04 and 05 will add the messages that follow.

| Option | Trade-off |
|---|---|
| **POSIX sockets** | No dependency. The Dev Container (Linux) and macOS have them. No Windows. |
| Boost.Asio or standalone Asio | Portable and asynchronous, but a large dependency for one connection per worker. |

## Decision

- `net/` holds four small parts, one job each:
  - `Connection` owns a TCP socket: it writes bytes and reads exactly `n` bytes, with an optional deadline. `Listener` accepts connections.
  - `message.hpp` frames messages: `sendMessage`, `receiveMessage` (it refuses a length of 0 or over 64 MiB, and bytes that aren't a JSON object with a string `type`) and `textField`.
  - `Worker::join` sends `hello` and waits for `welcome` without a time limit. `Worker::run` connects again 1 s after any failure, prints the reason, and never stops.
  - `Controller::accept` waits 10 s at most for a complete `hello`, then answers `welcome` with a new id, or `error` with a reason, and closes.
- A message is a `nlohmann::json`: the library becomes a public dependency of `raytracer_core`, not only of `SceneLoader` ([ADR 0012](0012-json-scene-files.md)).
- `raytracer controller PORT` and `raytracer worker HOST PORT GROUP LOGIN` start each side. The RFC fixes no port, so it is given on the command line.

## Status

Proposed

## Consequences

- Parts 04 and 05 add message types in `Worker` and `Controller`. The framing and the sockets do not change.
- The controller answers one `hello` at a time: a connection that sends nothing delays the next one by 10 s at most.
- Left for part 04: the controller's check, before it accepts any worker, that its largest message (the scene) is under 64 MiB. `sendMessage` already refuses a message over the limit.
- Windows would need its own `Connection` and `Listener`.
