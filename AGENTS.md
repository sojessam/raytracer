# Agent Instructions

## Build, Run, and Test Commands

Use the root [`Makefile`](Makefile) shortcuts (which automatically run inside the Dev Container via Docker Compose if `cmake` is not installed on the host):

```bash
make build      # Configure CMake and compile all targets
make start      # Build and run ./build/raytracer (alias: make run)
make test       # Build and run Catch2 tests via CTest
make clean      # Remove build/
make container  # Open an interactive shell in the Dev Container
```

Underlying CMake / CTest commands (when inside the Dev Container):

```bash
# Configure
cmake -B build -G Ninja -DCMAKE_BUILD_TYPE=Debug

# Build
cmake --build build

# Run
./build/raytracer

# Test
ctest --test-dir build --output-on-failure
```

## Coding Style

- All private member variables must have a `_` prefix (e.g., `_x`, `_y`, `_z`).
- Do not use the `get` prefix for getters/accessors; it is redundant (e.g., use `x()` instead of `getX()`).
- Test files must follow the Single Responsibility Principle (SRP): each class has its own dedicated test file in `tests/` (e.g., `tests/math/test_vector.cpp` for `Vector`).

## Architecture Decision Records (`docs/adr/`)

- Our architecture decisions are in [`docs/adr/`](docs/adr/): read them before changing the build, the tools, or the test setup.
- Never go against an accepted ADR: to change a decision, write a new ADR with status `Proposed` and ask the user.
- Never set an ADR to `Accepted`.

## Project Governance & Contribution Files

- [README.md](README.md) — Project overview, setup, and TDD guide
- [CONTRIBUTING.md](CONTRIBUTING.md) — Contributor workflow (Dev Container, `make` commands, TDD, ADRs)
- [CODE_OF_CONDUCT.md](CODE_OF_CONDUCT.md) — Community Code of Conduct
- [LICENSE](LICENSE) — MIT License
- [.github/workflows/ci.yml](.github/workflows/ci.yml) — GitHub Actions CI pipeline
- [.github/PULL_REQUEST_TEMPLATE.md](.github/PULL_REQUEST_TEMPLATE.md) & [.github/ISSUE_TEMPLATE/](.github/ISSUE_TEMPLATE/) — PR and Issue templates
