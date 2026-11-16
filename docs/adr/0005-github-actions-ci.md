# 5. Use GitHub Actions with the Dev Container for Continuous Integration

## Context

As we prepare the repository for contributions, we need automated Continuous Integration (CI) to verify that every pull request compiles cleanly and passes all unit tests before merging, using the exact same toolchain that developers use locally.

Alternatives considered:
- **Running tests manually before merging**, which can be forgotten or skipped.
- **Installing C++ compilers and dependencies directly on the GitHub Actions runner VM**, which can drift from the versions defined in `.devcontainer/Dockerfile`.

## Decision

We will use **GitHub Actions** (`.github/workflows/ci.yml`) configured to build and run the project's **Dev Container** (`.devcontainer/Dockerfile`) on every push to `main` and every pull request, executing the CMake build and CTest suite inside the container.

## Status

Proposed

## Consequences

**Positive:**
- Guarantees that CI runs inside the exact same Debian Bookworm C++20 environment defined in `.devcontainer/Dockerfile` (ADR 0001).
- Automatically catches compilation errors and failing unit tests on every pull request.

**Downsides:**
- Building the container image in CI takes longer than running directly on a bare runner unless Docker layer caching is warm.
- Ties the automated CI pipeline configuration to GitHub's workflow syntax (`.github/workflows/`).

