# 1. Use Dev Containers for a Cross-Platform Development Environment

## Context

The team works across different host operating systems (macOS, Linux, and Windows) and editors (VS Code, Zed, and terminal workflows) to build a C++20 raytracer. Installing and maintaining identical versions of C++ compilers (`clang`, `g++`, MSVC), CMake, Ninja, `clangd`, and testing libraries natively on each developer's machine (via Homebrew, `apt`, Nix, or Visual Studio Installer) can lead to environment drift and platform-specific build issues.

Alternatives considered:
- **Native host installation** (using OS package managers such as Homebrew on macOS, `apt` on Debian/Ubuntu, Nix, or Visual Studio tools on Windows).

## Decision

We will use a **Dev Container** (`.devcontainer/Dockerfile` and `.devcontainer/devcontainer.json`, alongside `docker-compose.yml` for terminal usage) based on `mcr.microsoft.com/devcontainers/base:bookworm` with the C++20 toolchain (`build-essential`, `clang`, `clangd`, `cmake`, `ninja-build`, `lldb`, `gdb`) pre-installed.

## Status

Proposed

## Consequences

**Positive:**
- Every developer gets an identical, reproducible Linux C++20 environment regardless of their host OS.
- Editor tooling (`clangd`, CMake, Ninja, debuggers) works consistently in VS Code, Zed, and via Docker Compose from the terminal without requiring host-level C++ toolchain installations.

**Downsides:**
- Requires Docker (e.g., Docker Desktop or OrbStack) to be installed and running on the host machine, which adds disk space and memory/CPU overhead.
- Not all editors natively support the proprietary `vscode-remote://dev-container` URI handler, requiring a `docker compose` terminal fallback when outside supported Dev Container clients.

