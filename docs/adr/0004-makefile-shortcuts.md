# 4. Use a Root Makefile for Build, Run, Test, and Clean Shortcuts

## Context

CMake and CTest require multi-flag commands (`cmake -B build -G Ninja -DCMAKE_BUILD_TYPE=Debug`, `cmake --build build`, `ctest --test-dir build --output-on-failure`) that are harder to remember than task-runner shortcuts like `npm run build` or `npm test`. Furthermore, when working from a host terminal without `cmake` installed locally, developers must remember to run commands inside the Dev Container.

Alternatives considered:
- **Typing raw CMake, CTest, and Docker Compose commands manually**, which is verbose and error-prone.
- **Custom shell scripts (`scripts/build.sh`, etc.)** or third-party task runners like **`just`**, which either scatter scripts across multiple files or require installing an extra tool on the host OS.

## Decision

We will provide a root **`Makefile`** that wraps CMake, CTest, and Docker Compose into short commands (`make build`, `make start` / `make run`, `make test`, `make clean`, and `make container`), automatically running inside the Dev Container via `docker compose` when `cmake` is not installed on the host.

## Status

Proposed

## Consequences

**Positive:**
- Provides familiar, memorable commands (`make build`, `make start`, `make test`, `make clean`) analogous to `npm run` scripts.
- GNU `make` is already pre-installed on macOS, Linux, and inside the Dev Container (`build-essential`), requiring no extra host dependencies.

**Downsides:**
- Adds a thin wrapper layer on top of CMake that must be kept in sync if build flags or binary paths change.
- Native Windows hosts outside WSL or the Dev Container may not have `make` installed by default.

