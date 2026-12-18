# 20. Shade and reflect as RFC 02 and RFC 07's conformance scenes do

## Context

Our renderer failed RFC 07's suite (`conformance/`, [ADR 0019](0019-acceptance-rfc-07.md)): the sky and the points in shadow were right, every lit surface was wrong, and so was the front of the cube in `mesh`. Three local rules, chosen before the class had one, were the cause:

| Rule | Ours | The suite's check pixels |
|---|---|---|
| Lambert ([ADR 0011](0011-directional-shadows.md)) | `colour × (ambient + (1 − ambient) × N·L)` | `colour × (ambient + N·L)`: the `shadow` floor at (20, 170) is `0.5 × (0.1 + 0.7605)`, (109, 109, 109). We gave (100, 100, 100). |
| Reflection ([ADR 0009](0009-mirrors-reflectivity.md)) | `shade × (1 − reflectivity) + seen × reflectivity` | `shade + reflectivity × seen`: the `mirror` floor at (20, 170) is `0.4303 + 0.5 × sky`, (167, 188, 218). |
| Normal | as wound: a triangle facing away from the ray got only `ambient` | turned towards the ray: the `mesh` cube's front face, wound backwards on purpose, is (116, 15, 12). |

[RFC 02](https://github.com/glassworks/raytracer-rfc/blob/main/rfc/02-rendering-rules.md) is still a Draft. Its section 2.2 (shadows and ambient) is announced but not written, and it lists as open how a polished surface mixes its colour with its reflection, whether triangles are two-sided, and what a point in shadow gets. Its Rationale gives one formula, `colour × (ambient + n·l) + reflectivity × sky`, which fits the client's `set.png` (the lit floor of set 1, (144, 157, 174)). The suite's README files use that same formula on every check pixel.

## Decision

- `LambertShader` returns `colour × (ambient + N·L)`. `N·L` is 0 when the sun is hidden or behind the surface, so a point in shadow gets `colour × ambient`. Nothing clamps the sum: it may go above 1 until `toByte` ([ADR 0015](0015-rendering-rules-rfc-02.md)).
- `RayTracer::trace` returns `shade + reflectivity × seen`: a polished surface keeps its whole colour, and its reflection is added on top.
- `RayTracer::trace` turns the hit's normal towards the ray (`N · D > 0` → `−N`) before it lights the point, starts the shadow ray or reflects. Every surface is two-sided, whatever the winding of a triangle.
- The offsets (`1e-6`) and the bounce limit do not change.

## Status

Proposed

## Consequences

- With a Release build, `flat` (`--exact`), `shadow`, `mirror`, `mesh` and `obj-forms` are byte for byte the expected images, and every check pixel of the README files is exact. `set-1` passes with 7 mismatched pixels out of 2,073,600. They are on one line, where two triangles of the cube share an edge, seen in the floor: a ray slips between them through floating-point rounding.
- A colour can reach `1 + ambient` before reflection, and more with it: only the byte conversion clamps.
- It replaces the Lambert rule of ADR 0011 and the blend of ADR 0009. Those are still Proposed, so this ADR does not change their status. They now point here.
- When RFC 02 publishes section 2.2, this ADR must be checked against it. If the class picks another rule, the suite's expected images change with it.
- Left out: a watertight triangle test, which would remove the 7 pixels of `set-1`. Worth it if RFC 07's measured limits (`P_image`, `P_cell`, `Q`) turn out tighter than those pixels.
