# Agent Instructions

## Build, Run, and Test Commands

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

*(If running from a host terminal without native CMake/Ninja installed, run inside the container via `docker compose run --rm dev bash` first.)*

## Architecture Decision Records (`docs/adr/`)

- Our architecture decisions are in `docs/adr/`: read them before changing the build, the tools, or the test setup.
- Never go against an accepted ADR: to change a decision, write a new ADR with status `Proposed` and ask the user.
- Never set an ADR to `Accepted`.

