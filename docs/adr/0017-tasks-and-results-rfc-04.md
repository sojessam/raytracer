# 17. Share a render between workers as RFC 04 says

## Context

The class [RFC 04](https://github.com/glassworks/raytracer-rfc/blob/main/rfc/04-tasks-and-results.md) defines the messages that follow `welcome` ([ADR 0016](0016-connection-rfc-03.md)): one `scene` per connection, then `ready` → `task`, `idle` or `done`, and `result` or `task-error`. Rectangles are at most 64 by 64 pixels and pixels travel as base64 RGB bytes. A worker must never read the scene from its own disk.

The RFC's text calls `scene` "the scene object", but its example holds "the base64 of the scene file". We follow the example: the file's own bytes keep part 01's rules intact, such as refusing a repeated field, which a JSON object inside the message would already have lost.

## Decision

- `SceneLoader::read` takes a `ModelReader`, a function that gives the bytes of a model from its checked `obj` path. `load` reads them from the scene's folder. The worker reads them from the message.
- `net/` gets one part per job:
  - `base64` encodes files and pixels.
  - `sceneMessage` reads the scene and each distinct model once, under its exact `obj` string, and refuses a message over 64 MiB before any worker comes. `readSceneMessage` reads it back with part 01's rules.
  - `RenderJob` cuts the image into tiles `t-0001`, `t-0002`… of at most 64 by 64. It gives each tile out once, takes it back when released, keeps the first result, and builds the `Image`. A mutex guards it.
  - `serveWorker` is the controller's side of one connection. A `ready` from a worker that has a task outstanding gets no answer (erratum #30): answering it with the task again or with `idle` would make the copies never stop. A result that fails the format checks, a `task-error`, or a lost connection gives the tile back to the job.
  - `Worker::serve` is the worker's side. It sends `ready` when nothing is waiting, sends it again after 1 s without an answer, waits 200 ms after `idle`, and stops after `done`. A task that arrives without a `ready` came while it rendered: it answers `busy`.
- `raytracer controller PORT SCENE OUTPUT` serves each worker on its own thread, saves the image once every tile is complete, then waits for the sessions to end.

## Status

Proposed

## Consequences

- A render shared between workers gives the same bytes as a local render: `toByte(byte / 255)` gives back the same byte for all 256 values.
- Part 05 decides what happens to a slow or silent worker. Until then a tile stays with its worker until it comes back, is refused, or the connection closes. A worker that stays connected but silent keeps the controller from ending, after the image is saved.
- Part 07's comparison is not defined yet: a result that passes the format checks completes its tile.
