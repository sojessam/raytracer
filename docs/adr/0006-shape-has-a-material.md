# 6. A shape has a material

## Context

The scene has two shapes (`Sphere`, `Plane`) and two materials (`FlatShader`, `LambertShader`). Each shape must know how its surface responds to light.

If we make the material part of the shape's type with inheritance (e.g. `LambertSphere : Sphere`), we need a new class for every combination of shape and material. It also fixes the material at compile time, preventing dynamic scenes loaded from a file.

We need a way to pair any shape with any material at runtime.

## Decision

Every shape holds a `std::shared_ptr<Material>`, passed to it at construction.

When a shape is hit, it puts its material pointer into the `Hit` it returns. The renderer calls `Material::shade` through that pointer without needing to know which shape was hit.

## Status

Proposed

## Consequences

- Shapes and materials vary independently: a new shape needs no material changes, and a new material needs no shape changes.
- Any shape can be paired with any material at runtime, and multiple shapes can share the same material.
- `Sphere` and `Plane` both store their own `_material`, duplicating accessors until a common base class or helper holds it.
- A shape can receive a null material pointer, requiring a fallback or check during shading.

## Left out for now

- **Holding materials in a common `Shape` base class.** Worth it if shapes share enough state to justify an abstract base class instead of an interface.
- **Texture coordinates (UV mapping).** Worth it when materials need image textures instead of solid colours.
