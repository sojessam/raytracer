# 15. Follow the class RFC 02 rendering rules

## Context

The class [RFC 02](https://github.com/glassworks/raytracer-rfc/blob/main/rfc/02-rendering-rules.md) fixes three rules so that every group's image matches the client's: the colour of a ray that hits nothing (2.1), how a colour becomes a byte (2.3), and which ray goes through a pixel (2.5). `PngSaver` and `JpegSaver` each had their own copy of the conversion, and both rounded. `Camera` gave its rays a direction that was not unit length.

## Decision

- One free function, `toByte` in `render/colour.hpp`, turns a component into a byte: clamp to `[0, 1]`, multiply by 255, truncate. Both savers use it. Nothing else clamps: `Colour` sums may go above 1 until then.
- `Camera::rayThroughPixel` keeps its formula, which is already the RFC's, and normalises the direction.
- `RayTracer` already gives `background` to every camera or reflected ray that hits nothing. The sky is not lit, and it does not depend on the ray's direction.

## Status

Proposed

## Consequences

- The sky of `set-1` is `(114, 158, 216)`, as in the client's renders. A colour of `0.5` is now 127, not 128.
- A new image format gets the same bytes by calling `toByte`.
- The other open questions of RFC 02 (the colour of a ray that runs out of bounces, shadows and ambient, offsets) are left as they are until the RFC answers them. [ADR 0020](0020-shading-as-rfc-02-and-07.md) settles ambient, the reflection mix and two-sided surfaces from RFC 02's Rationale and RFC 07's conformance scenes.
