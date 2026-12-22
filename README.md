# C++ Raytracer — Project Bootstrap

A cross-platform C++20 project template configured with **CMake**, **Dev Containers** (for VS Code, Zed, and Docker CLI), **`make` shortcuts**, and **Catch2 + CTest** for Test-Driven Development (TDD).

---

## Quick Start (`make` Shortcuts)

Just like `npm run` scripts, you can use the root [`Makefile`](Makefile) from your terminal (if `cmake` is not installed on your host OS, `make` will automatically run the commands inside the Dev Container via Docker Compose):

```bash
make build      # Configure CMake and compile all targets
make start      # Build and render assets/demo.json (alias: make run)
make test       # Build (if needed) and run the Catch2 unit test suite via CTest
make clean      # Remove the build/ directory
make container  # Open an interactive bash shell inside the Dev Container
```

To render a different scene and save a PNG:

```bash
make run SCENE=path/to/scene.json OUTPUT=image.png
```

The default scene is `assets/demo.json`, with output in `image.jpg`.
Scene files follow the class [scene format](https://github.com/glassworks/raytracer-rfc/blob/final/rfc/01-scene-format.md)
(RFC 01, version 1.0): spheres, planes and OBJ meshes. Mesh paths are relative to
the scene file, in its folder or below it, and `position` places the model's origin. When Make uses Docker
Compose, keep the scene, its models and the output under the project directory.

A controller can share a render between workers over TCP, as the class
[connection](https://github.com/glassworks/raytracer-rfc/blob/final/rfc/03-connection.md) and
[tasks](https://github.com/glassworks/raytracer-rfc/blob/42438537f6e1f28dec2c99ead4f6a7bd61eff2e5/rfc/04-tasks-and-results.md) RFCs specify.

From the dev container, run `make build` once. Start the controller in one
terminal and a worker in another.

```bash
make controller SCENE=assets/demo.json PORT=4242
make worker CONTROLLER=127.0.0.1:4242 GROUP=rayban LOGIN=alice
```

The controller sends the scene and its models to each worker, gives them 64 by 64
rectangles to render, and saves the image when every rectangle is back. A worker
started before its controller, or that loses it, connects again every second, and
serves every render after it.

The implementation uses the [final RFC snapshot](https://github.com/glassworks/raytracer-rfc/tree/final)
and the later merged [Part 04 erratum](https://github.com/glassworks/raytracer-rfc/pull/30)
and [Part 07 draft](https://github.com/glassworks/raytracer-rfc/pull/22).
[Part 05 is still under review](https://github.com/glassworks/raytracer-rfc/pull/21).
To meet the client's reassignment requirement, this controller closes a worker
connection after 15 seconds without a complete message and makes any unfinished
tile available on the next `ready` from another worker. A partial frame leaves
the deadline unchanged.

As the [run report](https://github.com/glassworks/raytracer-rfc/blob/final/rfc/06-run-report.md)
RFC says, the controller prints `join`, `left` and `progress` lines during the render,
then three `summary` lines. Each run leaves a folder `runs/YYYYMMDDTHHMMSSZ/` with
`image.png` and `report.json`: every worker, task and attempt, with times in
milliseconds since the start. `Ctrl+C` stops the run: the report is still written,
with the status `failed`, and there is no image.

The [acceptance](https://github.com/glassworks/raytracer-rfc/blob/42438537f6e1f28dec2c99ead4f6a7bd61eff2e5/rfc/07-acceptance.md)
RFC compares an image with its expected image. `make conformance` renders every scene of
[`conformance/`](conformance/) and checks it with `node conformance/compare.mjs`
(Node.js 20 or later).

---

## Repository Structure

```text
.
├── .devcontainer/
│   ├── Dockerfile          # Debian 12 C++ image with Clang, GCC, CMake, Ninja, clangd, Catch2
│   └── devcontainer.json   # Dev Container config for VS Code and Zed
├── .github/
│   ├── ISSUE_TEMPLATE/     # Bug report and feature request templates
│   ├── PULL_REQUEST_TEMPLATE.md
│   └── workflows/ci.yml    # GitHub Actions CI running inside the Dev Container
├── docs/
│   ├── adr/                # Architecture Decision Records
│   ├── discovery/          # Project discovery report
│   └── domain-model.md     # Current domain model (Scene, Shape, Sphere, Plane, Material)
├── include/
│   └── greeter.hpp         # Header for the core library (sample Hello World API)
├── src/
│   ├── greeter.cpp         # Implementation of the core library
│   └── main.cpp            # CLI entry point (links against raytracer_core)
├── tests/
│   └── test_greeter.cpp    # Unit tests (links against raytracer_core + Catch2)
├── .clangd                 # Configures clangd LSP to read build/compile_commands.json
├── AGENTS.md               # Instructions for AI coding agents (referenced by CLAUDE.md)
├── CMakeLists.txt          # Cross-platform CMake build configuration
├── CODE_OF_CONDUCT.md      # Contributor Covenant Code of Conduct
├── CONTRIBUTING.md         # Contributor guide (Dev Container, make, TDD, ADRs)
├── docker-compose.yml      # Runs the Dev Container directly from any terminal
├── LICENSE                 # MIT License
└── Makefile                # Command shortcuts (build, start, test, clean, container)
```

> **Why separate `raytracer_core` and `main.cpp`?**
> In C++, unit test runners define their own `main()` function (`Catch2::Catch2WithMain`). By placing all project logic inside the `raytracer_core` library target and keeping `src/main.cpp` as a thin wrapper, both the `raytracer` executable and the `raytracer_tests` suite link against the exact same code.

---

## 1. Cross-Platform Setup Strategy

You can work either inside a reproducible **Dev Container** (recommended for team consistency across macOS, Linux, and Windows) or **natively** on your host OS.

### Option A: Using Dev Containers (Recommended)

Prerequisites: **Docker Desktop** (or OrbStack / Rancher Desktop / Docker Engine) running on your machine.

#### From Any Terminal or Editor (Antigravity / Zed / VS Code Terminal)
Run the `make` shortcuts directly (`make build`, `make start`, `make test`), or open an interactive shell inside the Linux container:

```bash
make container
# (which runs: docker compose run --rm dev bash)
```

#### In VS Code
1. Install the [Dev Containers extension](https://marketplace.visualstudio.com/items?itemName=ms-vscode-remote.remote-containers).
2. Open the repository folder in VS Code.
3. Open the Command Palette (`Cmd+Shift+P` on macOS / `Ctrl+Shift+P` on Windows & Linux) and run:
   **`Dev Containers: Reopen in Container`**

#### In Zed
1. Open the project in Zed.
2. Because `.clangd` is configured to read `build/compile_commands.json` and `CMAKE_EXPORT_COMPILE_COMMANDS` is enabled in `CMakeLists.txt`, Zed's `clangd` language server automatically picks up include paths and C++20 flags once `make build` has been run.

---

### Option B: Building Natively (macOS / Linux / Windows)

Prerequisites:
- **CMake** (3.20+)
- A **C++20 compiler** (`clang++`, `g++`, or MSVC)
- *(Optional)* **Ninja** for faster builds, and **Catch2** (if Catch2 v3 is not installed on your system, CMake will automatically download it via `FetchContent`).

Install prerequisites per platform:
- **macOS (Homebrew):** `brew install cmake ninja catch2`
- **Ubuntu/Debian:** `sudo apt install build-essential cmake ninja-build catch2`
- **Windows (winget / Visual Studio):** Ensure C++ CMake tools for Windows are installed via Visual Studio Installer.

---

## 2. Compiling & Running the Hello World Demo

Using `make` shortcuts:
```bash
make build
make start
```

Or using the underlying CMake commands directly:
```bash
cmake -B build -G Ninja -DCMAKE_BUILD_TYPE=Debug
cmake --build build
./build/raytracer
```

Expected output:
```text
Hello, World! Ready to trace rays.
```

---

## 3. Test-Driven Development (TDD) Guide

This project uses **[Catch2](https://github.com/catchorg/Catch2)** integrated with **CTest** (see [ADR 0003](docs/adr/0003-catch2.md)).

### Running the Tests

Using the `make` shortcut:
```bash
make test
```

Or via CTest / Catch2 directly:
```bash
ctest --test-dir build --output-on-failure
./build/raytracer_tests
```

### The TDD Cycle (Red → Green → Refactor)

When adding a new feature or class to the raytracer, follow the 3-step TDD loop:

#### 1. RED — Write a failing test first
Before writing implementation code, define the expected behavior in a test under `tests/`.

For example, suppose you are creating a `Vec3` class. Create `tests/test_vec3.cpp`:
```cpp
#include "vec3.hpp"
#include <catch2/catch_test_macros.hpp>

TEST_CASE("Vec3 default constructor initializes to zero", "[vec3]") {
    raytracer::Vec3 v;
    REQUIRE(v.x == 0.0);
    REQUIRE(v.y == 0.0);
    REQUIRE(v.z == 0.0);
}
```
Register the test file in `CMakeLists.txt` under `add_executable(raytracer_tests ...)`, then run `make test` and confirm that it fails (**Red**).

#### 2. GREEN — Write the minimal code to make the test pass
Create `include/vec3.hpp` (and `src/vec3.cpp` if needed, adding it to `raytracer_core` in `CMakeLists.txt`) with the simplest implementation that satisfies the test:
```cpp
#pragma once

namespace raytracer {
struct Vec3 {
    double x = 0.0;
    double y = 0.0;
    double z = 0.0;
};
} // namespace raytracer
```
Run `make test` and confirm all tests pass (**Green**).

#### 3. REFACTOR — Clean up while keeping tests green
Improve naming, structure, performance, or eliminate duplication, running `make test` after each change to guarantee nothing broke.

---

## 4. Contributing, Architecture Decisions, and Governance

- **Contributing Guide**: Read [CONTRIBUTING.md](CONTRIBUTING.md) for instructions on setting up the Dev Container, using `make` shortcuts, practicing TDD, and submitting Pull Requests.
- **Architecture Decision Records**: Read [`docs/adr/`](docs/adr/) before changing the build system, tools, or test setup:
  - [0001-dev-container.md](docs/adr/0001-dev-container.md) — Dev container for development
  - [0002-cmake.md](docs/adr/0002-cmake.md) — CMake and CTest for building and testing
  - [0003-catch2.md](docs/adr/0003-catch2.md) — Catch2 for unit testing
  - [0004-makefile-shortcuts.md](docs/adr/0004-makefile-shortcuts.md) — Root Makefile shortcuts
  - [0005-github-actions-ci.md](docs/adr/0005-github-actions-ci.md) — Continuous integration with GitHub Actions
  - [0006-shape-has-a-material.md](docs/adr/0006-shape-has-a-material.md) — A shape has a material
  - [0007-image-saver.md](docs/adr/0007-image-saver.md) — Image output via ImageSaver and PngSaver
  - [0008-jpeg-saver-stb.md](docs/adr/0008-jpeg-saver-stb.md) — JPEG output via JpegSaver and stb_image_write
  - [0009-mirrors-reflectivity.md](docs/adr/0009-mirrors-reflectivity.md) — Mirrors with material reflectivity and a dedicated ray tracer
  - [0010-mesh-and-obj-loader.md](docs/adr/0010-mesh-and-obj-loader.md) — Models as a Mesh of triangles, read from OBJ files
  - [0011-directional-shadows.md](docs/adr/0011-directional-shadows.md) — Directional shadows
  - [0012-json-scene-files.md](docs/adr/0012-json-scene-files.md) — JSON scene files
  - [0013-mirror-wraps-a-surface.md](docs/adr/0013-mirror-wraps-a-surface.md) — Mirror carries reflectivity and wraps a surface material
  - [0014-scene-format-rfc-01.md](docs/adr/0014-scene-format-rfc-01.md) — Follow the class RFC 01 scene format
  - [0015-rendering-rules-rfc-02.md](docs/adr/0015-rendering-rules-rfc-02.md) — Follow the class RFC 02 rendering rules
  - [0016-connection-rfc-03.md](docs/adr/0016-connection-rfc-03.md) — Connect workers to the controller as RFC 03 says
  - [0017-tasks-and-results-rfc-04.md](docs/adr/0017-tasks-and-results-rfc-04.md) — Share a render between workers as RFC 04 says
  - [0018-run-report-rfc-06.md](docs/adr/0018-run-report-rfc-06.md) — Report each run as RFC 06 says
  - [0019-acceptance-rfc-07.md](docs/adr/0019-acceptance-rfc-07.md) — Check images as RFC 07 says
  - [0020-shading-as-rfc-02-and-07.md](docs/adr/0020-shading-as-rfc-02-and-07.md) — Shade and reflect as RFC 02 and RFC 07's conformance scenes do
- **Domain Model**: [docs/domain-model.md](docs/domain-model.md) — the current classes and how they relate
- **Code of Conduct**: Please review our [CODE_OF_CONDUCT.md](CODE_OF_CONDUCT.md).
- **License**: Released under the [MIT License](LICENSE).
