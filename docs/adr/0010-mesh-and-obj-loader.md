# 10. Models as a Mesh of triangles, read from OBJ files by ObjLoader

## Context

Artists model objects in other tools and export them as Wavefront OBJ files. The ray tracer must render these models: one object made of many triangles.

We already have `Triangle`, and `Scene` only knows the `Shape` interface. Two questions are left: how a model fits in the scene, and what reads the OBJ file.

We compared these options for reading OBJ files:

| Option | Licence | Integration | Notes |
|---|---|---|---|
| **Our own `ObjLoader`** | — | No dependency | Reads `v` and `f` lines, which is all the geometry we render today. |
| tinyobjloader | MIT | One header, fetched with `FetchContent` | Complete: materials (`.mtl`), normals, texture coordinates, negative indices. Most of it we would not use yet. |
| Assimp | BSD | Big CMake build, many dependencies | Reads dozens of formats. Far too heavy for one format. |

## Decision

- **`Mesh` is a `Shape`** that holds a `std::vector<Triangle>`. Its `hit` returns the nearest hit among its triangles. `Scene` and `Camera` do not change.
- **`ObjLoader`** (in `io/`, like the image savers) turns an OBJ file into a `Mesh`. It reads the first three finite coordinates of each vertex and the positive vertex index of each face corner. It triangulates convex faces as a fan, and ignores comments and unsupported records.
- Invalid geometry records report the input file and line in a `std::runtime_error`. Faces require at least three corners and must reference existing vertices.
- `read(std::istream &)` does the parsing, so the tests need no files. `load(filepath)` opens the file and calls it.
- The whole mesh gets one material, passed to the loader ([ADR 0006](0006-shape-has-a-material.md)).
- Model files live in `assets/models/`. `.gitignore` ignores `*.obj` (compiled objects), so it has an exception for that folder.

## Status

Proposed

## Consequences

- A model is just another shape: anything that builds a `std::vector<Triangle>` (a new file format, a generated shape) can make a `Mesh` without touching the scene.
- No new dependency.
- `Mesh::hit` tests every triangle: the cost grows with the number of triangles. That is fine for small models.
- A face that is not convex is split wrongly by the fan.

## Left out for now

- **An acceleration structure (bounding box, BVH).** Worth it when models with thousands of triangles make renders slow.
- **Transforms (move, rotate, scale a model).** Today the OBJ coordinates are world coordinates. Worth it when one model is placed several times or in different scenes.
- **Smooth normals (`vn`), texture coordinates (`vt`), `.mtl` materials, negative indices.** Worth it when artists need them; switching to tinyobjloader then may be simpler than growing our own.
- **A `ModelLoader` interface.** Worth it when a second file format arrives, like `ImageSaver` for images ([ADR 0007](0007-image-saver.md)).
