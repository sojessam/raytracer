# 5. Continuous integration with GitHub Actions

## Context

When multiple people contribute, code that compiles on one machine can break on another. Merging untested changes risks breaking the `main` branch.

We want every pull request and push to `main` to build cleanly and pass all tests automatically.

## Decision

We use **GitHub Actions** (`.github/workflows/ci.yml`) to run CI.

The workflow builds the Dev Container image and runs `make test` inside it on every push to `main` and every pull request.

## Status

Proposed

## Consequences

- PRs cannot be merged if they break the build or fail any unit tests.
- CI runs in the exact same Debian environment as local development.
- Building the container image in CI takes time on cold caches.
- Workflows depend on GitHub's infrastructure and Actions syntax.

## Left out for now

- **Release artifact publishing.** Worth it when we produce downloadable binary releases.
- **Automated formatting checks (`clang-format`).** Worth it once the team agrees on a shared formatting config.
