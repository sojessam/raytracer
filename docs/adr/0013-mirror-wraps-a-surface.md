# 13. Mirror carries reflectivity and wraps a surface material

## Context

[ADR 0009](0009-mirrors-reflectivity.md) gave `Material` a `reflectivity()` and made `Mirror` a black reflective material. The JSON scene files ([ADR 0012](0012-json-scene-files.md)) describe each material with a `colour` *and* a `reflectivity`, for example a grey floor that reflects a little. To render that, the JSON branch first gave `LambertShader` a reflectivity too. Two classes then carried the same concept, with the same `[0, 1]` check copied in both.

We compared:

| Option | Trade-off |
|---|---|
| `LambertShader` and `Mirror` both carry reflectivity | Two places for one concept and one rule. |
| `Mirror` stays black, the JSON colour is dropped when reflectivity > 0 | Simplest, but a reflective floor or coloured mirror renders black. |
| `Mirror` takes a plain colour | The surface is no longer shaded by the light. |
| **`Mirror` wraps a surface material** | One owner for reflectivity, and any material can become reflective. |

## Decision

- `Mirror` is the only material that carries a reflectivity. `LambertShader` and `FlatShader` keep the default `0.0` from `Material`.
- `Mirror(reflectivity, surface)` takes an optional surface material and delegates its `shade` overloads to it. Without a surface it is black, as in ADR 0009.
- `SceneLoader` builds a `LambertShader` from the JSON `colour`. When `reflectivity` is above 0, it wraps that shader in a `Mirror`.

## Status

Proposed

## Consequences

- The reflectivity rule (`[0, 1]`, finite) lives in `Mirror` only.
- `RayTracer` is unchanged: it still blends the local shade and the reflected colour with `reflectivity()`.
- Any future material (a texture, a Phong shader) becomes reflective by being wrapped, without its own reflectivity.
