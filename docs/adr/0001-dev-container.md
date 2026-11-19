# 1. Dev container for development

## Context

We work across macOS, Linux, and Windows, using different editors like VS Code, Zed, and terminal tools. Setting up compilers, CMake, and `clangd` directly on each developer's machine takes time and leads to different compiler versions and broken builds across platforms.

We want every developer to have the exact same C++20 environment, ready on the first day.

## Decision

We use a **Dev Container** based on Debian Bookworm with the full C++20 toolchain (`clang`, `g++`, `cmake`, `ninja-build`, `clangd`, debuggers) pre-installed.

Developers on VS Code can open the container directly. Developers using Zed or the terminal can run inside the container through `docker compose run --rm dev`.

## Status

Proposed

## Consequences

- Everyone compiles and tests against the exact same Linux C++20 toolchain.
- `clangd` language support and debuggers work without installing C++ tools on the host.
- Developers must have Docker installed and running.
- Builds and containers consume disk space and memory on the host.

## Left out for now

- **Native host toolchain setup.** Worth it if Docker overhead slows down a developer's machine and they prefer local builds.
- **Multiple container images per compiler.** Worth it when we need to test both GCC and Clang in separate builds.
