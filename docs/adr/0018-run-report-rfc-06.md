# 18. Report each run as RFC 06 says

## Context

The class [RFC 06](https://github.com/glassworks/raytracer-rfc/blob/main/rfc/06-run-report.md) asks the controller for two traces of a render: lines on standard output as things happen (`join`, `left`, `progress`, `summary`, `error scene`), and a run folder `runs/YYYYMMDDTHHMMSSZ/` with `image.png` and `report.json`, checked by [its schema](https://github.com/glassworks/raytracer-rfc/blob/main/rfc/06-run-report.schema.json). Times come from the controller's clock only, in milliseconds since `started_at`.

## Decision

- `net/` gets three parts, one job each:
  - `sha256` hashes the raw bytes of the scene file and of each model, written by hand like `base64`, with no new dependency.
  - `RunClock` holds `started_at` (system clock, for the UTC date) and counts milliseconds on the steady clock.
  - `RunReport` records workers and attempts, as the sessions report them, under a mutex. It prints the lines as events happen, and builds `report.json` and the `summary` lines from the same data. `sceneReport` and `createRunFolder` (with `-2`, `-3`… when the folder exists) sit next to it.
- `serveWorker` reports each attempt: `kept`, `rejected`, `failed`, `lost` (the connection closed while the worker had the task), `late`. `RunReport::end` cancels the attempts still open.
- `Connection` throws `Disconnected` when the peer or the network closes, so that a session tells `disconnect` from `error`. Another failure is a protocol `error`.
- `RenderJob::stop` ends the render before it is finished. The controller stops on `SIGINT` or `SIGTERM`, and never because no worker is connected. Once the render is complete or stopped, each session closes its connection within 100 ms, and the worker is recorded as `done` or `stopped`.
- `started_at` is taken once `sceneMessage` has read and accepted the scene and its models. A scene part 01 refuses prints `error scene <reason>`, exits with status 1, and leaves no folder. The 64 MiB check moves from `sceneMessage` to the controller: a scene message over the limit is a stopped run, with a report.
- `PngSaver` writes 8-bit RGB, without an alpha channel. `image.png` is written from the job's bytes, which `toByte` gives back unchanged ([ADR 0017](0017-tasks-and-results-rfc-04.md)). Both files are written under a `.tmp` name, then renamed.
- `raytracer controller PORT SCENE` no longer takes an output path: the image goes to the run folder. The exit status is 0 for `success`, 1 for `failed`.
- `build` is written from `NDEBUG`. `git_commit` is optional and left out.

## Status

Proposed

## Consequences

- Without part 05, a tile has one attempt at a time: `late` and `timeout` don't occur yet, and `cancelled` only in a stopped run. Part 05 adds them through the same `RunReport` methods.
- `last_message_ms` is the last complete message of the worker, or its `welcome` if it sent nothing since.
- A session that reads half a message when the run ends waits for the rest, like any read without a deadline: part 05 decides when a worker is silent.
- A worker's connection stays open while the run lasts, then closes: one that was idle may see a closed connection instead of `done`, and connects again 1 s later, as part 03 says.
