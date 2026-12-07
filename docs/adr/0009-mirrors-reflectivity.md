# 9. Mirrors: the material says how much it reflects, the camera traces the bounce

## Context

We want mirrors: a ray that hits a mirror carries on in a new direction, and what it sees becomes part of the mirror's colour.

A material colours a hit from the hit and the light alone (`Material::shade`). To know what a mirror sees, someone has to trace a second ray through the whole scene, and do it again when that ray hits another mirror. We must choose who does it.

| Option | What changes | Notes |
|---|---|---|
| **`Material` gets `reflectivity()` (0 by default); `Camera::trace` follows the bounce** | One virtual method with a default; `Camera::trace` recurses | Materials stay simple and do not know the scene. Existing materials do not change. |
| `shade` receives the `Scene` (or the `Camera`) | Every `shade` signature and every material | Each material could trace rays, but every material now depends on the scene, even those that never reflect. |
| `Camera` checks `dynamic_cast<Mirror *>` | `Camera` only | The camera must know every reflective class: a new one means changing the camera. |

## Decision

- `Material` gets `virtual double reflectivity() const`, which returns `0.0` by default: from 0 (no mirror) to 1 (perfect mirror).
- `Mirror` is a new `Material`: a black surface whose reflectivity is given at construction.
- `Vector::reflected(normal)` gives the new direction: `d - 2 (d · n) n`.
- `Camera::trace` mixes the two colours: `shade × (1 - reflectivity) + seen × reflectivity`, where *seen* is the colour traced along the reflected ray. The reflected ray starts a tiny step (`1e-6`) along its direction, so it does not hit the mirror it leaves.
- The recursion stops after 5 bounces and returns black, so two facing mirrors cannot loop forever.

## Status

Proposed

## Consequences

- `Shape`, `Scene`, `Hit`, `FlatShader` and `LambertShader` do not change.
- A new reflective material only overrides `reflectivity()`: the camera does not change.
- The camera now does more than one ray per pixel on mirrors: up to 6 with the limit of 5 bounces.
- The maximum number of bounces is fixed in the code.

## Left out for now

- **Coloured or diffuse mirrors** (a `Mirror` with its own colour, or wrapping another material). Worth it when a set needs tinted glass or polished metal.
- **A configurable number of bounces.** Worth it if scenes with many mirrors look wrong or render too slowly.
- **Refraction (glass, water).** It needs a second new direction and the Fresnel equations.
