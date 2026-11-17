# Contributing to Raytracer

Thank you for your interest in contributing! This document explains how to set up the development environment, build and test the project, follow our Test-Driven Development (TDD) workflow, and work with our Architecture Decision Records (ADRs).

By participating in this project, you agree to abide by our [Code of Conduct](CODE_OF_CONDUCT.md).

---

## 1. Setting Up the Dev Container

We use a Docker **Dev Container** (`.devcontainer/`) so every contributor works in the same Debian Bookworm C++20 environment with `clang`, `cmake`, `ninja`, `clangd`, and `Catch2` pre-installed.

Prerequisite: Have **Docker** (Docker Desktop, OrbStack, or Docker Engine) running on your machine.

- **From any terminal or editor (Recommended)**:
  You can run the `make` shortcuts directly from your host terminal (they will automatically execute inside the container if `cmake` is not installed on your host), or open an interactive shell inside the container with:
  ```bash
  make container
  ```
- **In VS Code**:
  Install the *Dev Containers* extension, open the Command Palette (`Cmd+Shift+P` / `Ctrl+Shift+P`), and select **`Dev Containers: Reopen in Container`**.
- **In Zed**:
  Open the repository in Zed. Once `make build` has been run, `.clangd` automatically points Zed's `clangd` language server to `build/compile_commands.json`.

---

## 2. Make Commands (Build, Run, Test, and Clean)

You do not need to memorize long CMake or CTest invocations. Use the root `Makefile` shortcuts:

| Command | Description | Underlying Command |
|---|---|---|
| `make build` | Configure CMake and compile all targets | `cmake -B build -G Ninja -DCMAKE_BUILD_TYPE=Debug && cmake --build build` |
| `make start` *(or `make run`)* | Build (if needed) and run the raytracer executable | `./build/raytracer` |
| `make test` | Build (if needed) and run the Catch2 unit test suite via CTest | `ctest --test-dir build --output-on-failure` |
| `make clean` | Delete the `build/` directory and all compiled artifacts | `rm -rf build` |
| `make container` | Start an interactive bash shell inside the Dev Container | `docker compose run --rm dev bash` |

---

## 3. Working with Test-Driven Development (TDD)

All new features and bug fixes in `raytracer_core` must be developed using **TDD** with **Catch2** and **CTest** (`tests/`):

1. **Red — Write a failing test first**:
   Add or update a `TEST_CASE` in `tests/` (and register any new test file in `CMakeLists.txt` under `raytracer_tests`). Run `make test` and verify that the test fails.
2. **Green — Make the test pass**:
   Write the minimal implementation code in `include/` and `src/` (registered under `raytracer_core` in `CMakeLists.txt`) required to satisfy the test. Run `make test` and verify all tests pass.
3. **Refactor — Clean up**:
   Improve code structure, naming, and clarity while running `make test` to ensure all tests remain green.

---

## 4. Architecture Decision Records (`docs/adr/`)

Our architectural and tooling choices are documented in [`docs/adr/`](docs/adr/) using Michael Nygard's ADR format (`Title`, `Context`, `Decision`, `Status`, `Consequences`).

Before changing the build system, tooling, or test setup:

1. Read the existing ADRs to understand what was decided and why.
2. Never act against an accepted ADR.
3. If you believe a different approach is better, write a new ADR with status `Proposed` and open a discussion issue before making any changes.
4. Do not set an ADR's status to `Accepted` yourself — that is the maintainer's decision.

---

## 5. Submitting a Pull Request

1. Fork the repository and create a branch from `main`.
2. Make your changes following the TDD workflow above.
3. Run `make test` and confirm all tests pass.
4. Open a pull request against `main`. The PR template will prompt you for the information needed.
5. CI will build the project and run the tests inside the Dev Container automatically. The PR cannot be merged until both pass.

