# 4. Root Makefile shortcuts

## Context

CMake and CTest commands are verbose (`cmake -B build -G Ninja ...`, `ctest --test-dir build ...`). When a developer is outside the Dev Container on their host terminal, they also have to prepend `docker compose run --rm dev`.

We want short, memorable commands like `make build` and `make test` that work whether CMake is installed on the host or only inside Docker.

## Decision

We provide a root **`Makefile`** with everyday shortcuts: `make build`, `make start`, `make test`, `make clean`, and `make container`.

After `make build`, `make controller SCENE=file PORT=port` and
`make worker CONTROLLER=host:port GROUP=name LOGIN=login` start the
corresponding modes of `raytracer`. Docker Compose publishes the controller's
port when the target is run from the host.

The Makefile detects if both `cmake` and `ninja` are installed on the host. If either is missing, it runs the commands inside the Dev Container via `docker compose`. Checking `cmake` alone is not enough: the build uses the Ninja generator, so a host with `cmake` but no `ninja` cannot build.

## Status

Proposed

## Consequences

- Common workflows take one short command (`make test`, `make build`).
- Developers without CMake on their host can still build and test without remembering Docker syntax.
- The Makefile is a wrapper and must be updated if build paths or flags change.
- `build/` is shared between the host and the container. A `build/` configured in one place fails in the other (CMake rejects a cache made under a different path), so a developer who switches must run `make clean` first.
- Windows hosts outside WSL may lack a native `make` command.

## Left out for now

- **A separate task runner like `just` or `task`.** Worth it if Make syntax becomes too limiting, but `make` is already pre-installed on macOS, Linux, and the container.
- **Watcher commands (`make watch`).** Worth it when we want tests to re-run automatically on file save.
