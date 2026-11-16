# C++ Raytracer — Project Bootstrap

A cross-platform C++20 project template configured with **CMake**, **Dev Containers** (for VS Code and Zed), and **GoogleTest** for Test-Driven Development (TDD).

---

## Repository Structure

```text
.
├── .devcontainer/
│   ├── Dockerfile          # Debian 12 C++ image with Clang, GCC, CMake, Ninja, clangd, GTest
│   └── devcontainer.json   # Dev Container config for VS Code and Zed
├── .clangd                 # Configures clangd LSP to read build/compile_commands.json
├── CMakeLists.txt          # Cross-platform CMake build configuration
├── include/
│   └── greeter.hpp         # Header for the core library (sample Hello World API)
├── src/
│   ├── greeter.cpp         # Implementation of the core library
│   └── main.cpp            # CLI entry point (links against raytracer_core)
└── tests/
    └── test_greeter.cpp    # Unit tests (links against raytracer_core + GoogleTest)
```

> **Why separate `raytracer_core` and `main.cpp`?**
> In C++, unit test runners define their own `main()` function. By placing all project logic inside the `raytracer_core` library target and keeping `src/main.cpp` as a thin wrapper, both the `raytracer` executable and the `raytracer_tests` suite can link against the exact same code.

---

## 1. Cross-Platform Setup Strategy

You can work either inside a reproducible **Dev Container** (recommended for team consistency across macOS, Linux, and Windows) or **natively** on your host OS.

### Option A: Using Dev Containers (Recommended)

Prerequisites: **Docker Desktop** (or OrbStack / Rancher Desktop / Docker Engine) running on your machine.

#### In VS Code
1. Install the [Dev Containers extension](https://marketplace.visualstudio.com/items?itemName=ms-vscode-remote.remote-containers).
2. Open the repository folder in VS Code.
3. Open the Command Palette (`Cmd+Shift+P` on macOS / `Ctrl+Shift+P` on Windows & Linux) and run:
   **`Dev Containers: Reopen in Container`**
4. Once the container finishes building, it automatically runs `cmake -B build -G Ninja` so IntelliSense (`clangd`) and CMake targets are ready immediately.

#### In Zed
1. Zed supports Dev Containers and `clangd` out of the box.
2. Open the project in Zed and connect to the Dev Container (or use the Dev Container CLI below and attach Zed / run commands in the integrated terminal).
3. Because `.clangd` is configured to read `build/compile_commands.json` and `CMAKE_EXPORT_COMPILE_COMMANDS` is enabled in `CMakeLists.txt`, Zed's `clangd` language server automatically picks up include paths and C++20 flags once `cmake -B build` has been run.

#### From Any Terminal or Editor (Antigravity / Zed / VS Code Terminal)
If your editor doesn't support the proprietary VS Code `vscode-remote://dev-container` URI handler, or you simply want to stay in your current window and run commands inside the container via Docker:

```bash
# Open an interactive shell inside the Linux container:
docker compose run --rm dev bash
```

Once inside that container shell (`root@...:/workspaces/raytracer#`), run:
```bash
cmake -B build -G Ninja -DCMAKE_BUILD_TYPE=Debug
cmake --build build
./build/raytracer
ctest --test-dir build --output-on-failure
```

---

### Option B: Building Natively (macOS / Linux / Windows)

Prerequisites:
- **CMake** (3.20+)
- A **C++20 compiler** (`clang++`, `g++`, or MSVC)
- *(Optional)* **Ninja** for faster builds, and **GoogleTest** (if GoogleTest is not installed on your system, CMake will automatically download it via `FetchContent`).

Install prerequisites per platform:
- **macOS (Homebrew):** `brew install cmake ninja googletest`
- **Ubuntu/Debian:** `sudo apt install build-essential cmake ninja-build libgtest-dev`
- **Windows (winget / Visual Studio):** Ensure C++ CMake tools for Windows are installed via Visual Studio Installer.

---

## 2. Compiling & Running the Hello World Demo

### Step 1: Configure the project
Generate the build system inside the `build/` directory:

```bash
cmake -B build -DCMAKE_BUILD_TYPE=Debug
```
*(Tip: Add `-G Ninja` if you have Ninja installed for faster builds.)*

### Step 2: Compile all targets
Compile both the main executable and the test suite:

```bash
cmake --build build
```

### Step 3: Run the Hello World executable
```bash
./build/raytracer
```
*(On Windows with multi-config generators like Visual Studio: `.\build\Debug\raytracer.exe`)*

Expected output:
```text
Hello, World! Ready to trace rays.
```

---

## 3. Test-Driven Development (TDD) Guide

This project uses **[GoogleTest](https://google.github.io/googletest/)** integrated with **CTest**.

### Running the Tests

Run tests via CTest (recommended):
```bash
ctest --test-dir build --output-on-failure
```

Or run the GoogleTest binary directly for detailed colorized output and test filtering:
```bash
./build/raytracer_tests
```

Run a specific test using a filter:
```bash
./build/raytracer_tests --gtest_filter="GreeterTest.GreetsCustomName"
```

---

### The TDD Cycle (Red → Green → Refactor)

When adding a new feature or class to the raytracer, follow the 3-step TDD loop:

#### 1. RED — Write a failing test first
Before writing implementation code, define the expected behavior in a test under `tests/`.

For example, suppose you are creating a `Vec3` class. Create `tests/test_vec3.cpp`:
```cpp
#include "vec3.hpp"
#include <gtest/gtest.h>

TEST(Vec3Test, DefaultConstructorInitializesToZero) {
    raytracer::Vec3 v;
    EXPECT_DOUBLE_EQ(v.x, 0.0);
    EXPECT_DOUBLE_EQ(v.y, 0.0);
    EXPECT_DOUBLE_EQ(v.z, 0.0);
}
```
Register the test file in `CMakeLists.txt` under `add_executable(raytracer_tests ...)`, then run:
```bash
cmake --build build && ctest --test-dir build --output-on-failure
```
Confirm that it fails to compile or fails the assertion (**Red**).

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
Recompile and run the tests:
```bash
cmake --build build && ctest --test-dir build --output-on-failure
```
Confirm all tests pass (**Green**).

#### 3. REFACTOR — Clean up while keeping tests green
Improve naming, structure, performance, or eliminate duplication, running `cmake --build build && ctest --test-dir build --output-on-failure` after each change to guarantee nothing broke.

---

### Common GoogleTest Assertions Reference

| Assertion | Description |
|---|---|
| `EXPECT_TRUE(condition)` | `condition` is true |
| `EXPECT_FALSE(condition)` | `condition` is false |
| `EXPECT_EQ(val1, val2)` | `val1 == val2` |
| `EXPECT_NE(val1, val2)` | `val1 != val2` |
| `EXPECT_DOUBLE_EQ(val1, val2)` | Two `double` values are within 4 ULPs of each other |
| `EXPECT_NEAR(val1, val2, abs_error)` | `\|val1 - val2\| <= abs_error` (great for floating-point math!) |
| `ASSERT_...` | Same as `EXPECT_...`, but aborts the current test function immediately on failure |

