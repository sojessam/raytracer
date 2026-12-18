# 11. Directional shadows use a visibility ray

## Context

The scene has one directional light. The renderer must account for surfaces between a hit and the sun, including when a reflected ray reaches the hit. The client's scene also supplies an ambient light fraction.

## Decision

- For a sun-facing hit, `RayTracer` checks visibility using a ray toward the sun. Its origin is offset by `1e-6` along the hit normal. `Scene::occluded` stops at the first positive intersection through `Shape`, treating all geometry as opaque.
- `Material::shade` receives the local lighting conditions (direction, sun visibility and ambient fraction). Materials do not query the scene. The Lambert shader multiplies its colour by `ambient + (1 - ambient) * diffuse` (*replaced by [ADR 0020](0020-shading-as-rfc-02-and-07.md): `ambient + diffuse`*). The diffuse term is zero when the sun is occluded and otherwise the non-negative cosine with the normal. The default ambient fraction is zero.
- Visibility affects the local Lambert shading. The colour arriving from a reflected ray is traced and shaded independently.

## Status

Proposed

## Consequences

- New shapes participate in shadows through the existing intersection contract.
- Occlusion adds an intersection query for each sun-facing hit, including hits on reflected paths.
- The [class rendering RFC](https://github.com/glassworks/raytracer-rfc/blob/main/rfc/02-rendering-rules.md) will settle the exact offsets and lighting formula. The local rule is provisional until that decision.
