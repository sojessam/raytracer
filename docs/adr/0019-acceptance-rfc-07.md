# 19. Check images as RFC 07 says

## Context

The class [RFC 07](https://github.com/glassworks/raytracer-rfc/blob/main/rfc/07-acceptance.md) accepts or refuses an image by comparing its PNG bytes with an expected image: per pixel with a tolerance `T`, on a fixed grid of 32 × 32 cells, with limits `P_image`, `P_cell` and `Q`. It asks for one tool, `conformance/compare.mjs`, in Node.js 20 with no dependency, and a suite in `conformance/`, one folder per scene.

## Decision

- `conformance/compare.mjs` follows section 7.6: it decodes 8-bit, non-interlaced PNGs (gray or colour, with or without alpha, which is dropped) with Node's own `zlib`, prints the size, the three most frequent colours, `differ`, `mismatch`, the largest channel difference and the worst cell, then `PASS` or `FAIL rule N`. Exit status 0, 1, or 2 when a file can't be read or decoded. A palette or 16-bit PNG fails rule 1.
- The limits are in one place at the top of the tool. `T` is 1. `P_image`, `P_cell` and `Q` are `null`, as the RFC's table says "to be measured": a `null` limit isn't applied. `--exact` sets every limit to 0.
- `conformance/` holds `flat`, written here from the RFC's example, with an `expected.png` written directly, and copies, byte for byte, of the class repository's scenes and of the client's set 1. `mirrors-0` and `mirrors-1` are not added: their expected images must be checked by hand and by two other groups first.
- `make conformance` renders each scene and runs the tool, with `--exact` for `flat`. The tool runs on the host's Node.js: the Dev Container ([ADR 0001](0001-dev-container.md)) is not changed.
- The controller doesn't check results while it renders (section 7.1): part 04's comparison stays the format checks ([ADR 0017](0017-tasks-and-results-rfc-04.md)).
- `PngSaver` now always writes 8-bit RGB. By default, lodepng picked a palette or fewer bits for an image with few colours, which RFC 06 and rule 1 refuse.

## Status

Proposed

## Consequences

- Until the limits are measured, an image of the right size passes when not exact, even a render that rounds: only `flat`, exact, catches rounding. Measuring them takes renders of set 1 from three groups (section 7.5), then one change at the top of the tool.
- The copies in `conformance/` must be updated by hand when the class repository changes them.
- `set-1` renders at 1920 × 1080: with the Debug build of `make conformance`, it takes several minutes.
