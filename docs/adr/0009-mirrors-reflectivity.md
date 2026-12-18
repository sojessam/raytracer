# 9. Mirrors with material reflectivity and a dedicated ray tracer

## Context

We want mirrors: a ray that hits a mirror carries on in a new direction, and what it sees becomes part of the mirror's colour.

A material colours a hit from the hit and the light alone (`Material::shade`). To know what a mirror sees, someone has to trace a second ray through the whole scene, and do it again when that ray hits another mirror. We must choose who does it.

| Option | What changes | Notes |
|---|---|---|
| **`Material` gets `reflectivity()` (0 by default) and `RayTracer::trace` follows the bounce** | One virtual method with a default and a dedicated `RayTracer` | Materials stay independent of the scene. `Camera` generates primary rays and `RayTracer` handles rendering. |
| `shade` receives the `Scene` | Every `shade` signature and every material | Each material could trace rays, but every material now depends on the scene, even those that never reflect. |
| `RayTracer` checks `dynamic_cast<Mirror *>` | `RayTracer` only | Each new reflective class would require changing the ray tracer. |

## Decision

- `Material` gets `virtual double reflectivity() const`, which returns `0.0` by default: from 0 (no mirror) to 1 (perfect mirror).
- `Mirror` is a black `Material` whose constructor throws `std::invalid_argument` for non-finite reflectivity or values outside `[0, 1]`.
- `Vector::reflected(normal)` gives the new direction: `d - 2 (d · n) n`.
- `RayTracer::trace` blends the local shade and the reflected colour using `shade × (1 - reflectivity) + seen × reflectivity`. *Replaced by [ADR 0020](0020-shading-as-rfc-02-and-07.md): `shade + reflectivity × seen`.* The reflected ray starts a tiny step (`1e-6`) along its direction to avoid an immediate hit on the same surface.
- Rendering allows up to five bounces by default. Reflection beyond the bounce limit contributes black, which bounds recursion between facing mirrors.

## Status

Proposed

## Consequences

- `Shape`, `Scene`, `Hit`, `FlatShader` and `LambertShader` do not change.
- A new material with specular reflection can override `reflectivity()` without changes to the ray tracer.
- `RayTracer` can trace up to six rays per pixel with the default limit of five bounces.

## Left out for now

- **Coloured or diffuse mirrors** (a `Mirror` with its own colour, or wrapping another material). Worth it when a set needs tinted glass or polished metal.
- **Exposing the bounce limit through the demo application.** Worth it if scenes with many mirrors look wrong or render too slowly.
- **Refraction (glass, water).** It needs a second new direction and the Fresnel equations.
