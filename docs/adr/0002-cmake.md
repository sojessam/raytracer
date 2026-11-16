# 2. Use CMake and CTest for Building and Running Tests

## Context

C++ does not have a single built-in cross-platform build system or test runner. Different platforms and compilers (`clang++`, `g++`, MSVC) require different compiler flags and build scripts, and running compiled test binaries manually becomes harder to manage as the project grows. We also need to generate `compile_commands.json` so `clangd` works in both VS Code and Zed.

Alternatives considered:
- **Invoking compilers directly or writing raw Makefiles / Ninja files by hand**, which are platform- or compiler-specific and harder to maintain across macOS, Linux, and Windows.
- **Running individual test binaries manually** instead of using a unified test runner.

## Decision

We will use **CMake** (`CMakeLists.txt`) to configure and generate the build system (targeting C++20, separating core logic into `raytracer_core` and the CLI into `raytracer`, and exporting `compile_commands.json`), and **CTest** as the unified test runner to discover and execute the test suite.

## Status

Proposed

## Consequences

**Positive:**
- Provides a single, cross-platform build configuration that works with Ninja, Make, and Visual Studio generators across Linux, macOS, and Windows.
- Automatically exports `compile_commands.json` for `clangd` language server support in Zed and VS Code.
- Integrates with CTest (`ctest --test-dir build --output-on-failure`) to run all registered unit tests consistently and fetch missing test dependencies via `FetchContent`.

**Downsides:**
- Requires an explicit two-step configure (`cmake -B build`) and build (`cmake --build build`) workflow, and `cmake` must be installed in the environment.
- CMake has its own domain-specific scripting language and configuration concepts that developers new to C++ must learn and maintain when adding new source or test files.

