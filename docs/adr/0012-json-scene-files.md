# 12. Read scene files with nlohmann/json

## Context

The client supplies the camera, image size, objects and lighting in a JSON scene file. The same file should configure local rendering and be available as input to the future controller. CMake manages the project's third-party dependencies.

| Library | Integration | Trade-off |
|---|---|---|
| [nlohmann/json](https://json.nlohmann.me/integration/cmake/) | Header-only with a CMake target | Its value API keeps field extraction and validation readable. |
| [RapidJSON](https://rapidjson.org/) | Header-only with DOM and SAX APIs | Its lower-level API is useful for parsing throughput. Loading a scene once per render gives little reason to optimise that path. |
| [Boost.JSON](https://www.boost.org/library/latest/json/) | Boost library with a CMake target | Adds the Boost dependency for a small input boundary. |

## Decision

- Use nlohmann/json v3.12.0, pinned by commit in CMake. Only the implementation of `SceneLoader` needs the JSON header.
- `SceneLoader::read` validates the scene fields and builds spheres, planes and meshes. `load` opens the file, establishes the directory for relative OBJ paths and adds the scene path to diagnostics. The JSON colour and reflectivity both contribute to the surface response.
- A `mesh` object references an `obj` file read by the existing `ObjLoader`. Its `position` translates the model from its local coordinates without affecting its normals.
- Configure the camera from `eye`, `screenCentre` and `screenWidth`. Convert `sun.direction`, the direction light travels, to the direction toward the sun. Pass the configured ambient fraction, background and reflection limit to the renderer.
- While the class RFC is a draft, the loader requires the fields for the supported object types. Object names are optional labels. Additional fields are ignored. Invalid required values report the corresponding field.
- Each rule is checked in one place. The loader checks what the domain cannot: required fields, JSON types, integers, image dimensions and colour components in `[0, 1]` (`Colour` allows values above 1 while shading). The domain constructors (`Camera`, `Scene`, `Sphere`, `Plane`, `Mirror`, `RayTracer`) check the other values and throw `std::invalid_argument`. The loader adds the JSON field to that message. `SceneFile` holds the configured `RayTracer`, so the loader builds it and reports its errors too.

## Status

Proposed

## Consequences

- The rendering and geometry classes consume C++ domain objects independently of the file format.
- `make run SCENE=path/to/scene.json OUTPUT=image.png` renders a scene locally using the existing PNG saver. The demo defaults to JPEG.
- The [scene format](https://github.com/glassworks/raytracer-rfc/blob/main/rfc/01-scene-format.md) and [rendering rules](https://github.com/glassworks/raytracer-rfc/blob/main/rfc/02-rendering-rules.md) can refine validation and rendering conventions.
