# 2. CMake and CTest for building and testing

## Context

C++ has no single standard build tool or test runner. Invoking compilers directly or writing raw Makefiles by hand is hard to maintain across compilers (`clang++`, `g++`) and platforms. We also need to feed `clangd` with a `compile_commands.json` so editors can autocomplete and navigate code.

We want one standard way to configure the project, build the library and executable, and run tests.

## Decision

We use **CMake** as the build system and **CTest** as the test runner.

The code is split into a library (`raytracer_core`) and an executable (`raytracer`). CMake generates `compile_commands.json` for `clangd`.

Tests are registered with CTest and run via `ctest --test-dir build --output-on-failure`.

## Status

Proposed

## Consequences

- One build configuration works with Ninja, Make, and Visual Studio generators.
- `clangd` finds includes and compiler flags automatically.
- Running tests is unified across all test binaries through CTest.
- Developers must learn CMake's configuration syntax.
- Building requires a two-step configure (`cmake -B build`) and build (`cmake --build build`).

## Left out for now

- **Installation and package targets.** Worth it when we package the ray tracer for distribution or system install.
- **Configurable compiler warning presets.** Worth it when we want strict CI warning flags separated from debug flags.
