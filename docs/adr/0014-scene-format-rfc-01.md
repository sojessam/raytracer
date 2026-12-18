# 14. Follow the class RFC 01 scene format

## Context

The class [RFC 01](https://github.com/glassworks/raytracer-rfc/blob/main/rfc/01-scene-format.md) defines the scene format that every group reads. [ADR 0012](0012-json-scene-files.md) ignored additional fields while that RFC was a draft. [ADR 0010](0010-mesh-and-obj-loader.md) left negative OBJ indices out. The RFC decides both differently, and adds rules for versions, repeated fields, model paths and the camera.

## Decision

- `SceneLoader` follows RFC 01, version `"1.0"`, in the same place and with the same helpers as before. It refuses the file and names the field:
  - a `version` that is not `"MAJOR.MINOR"` or whose major is not `1`. A file without `version` follows `"1.0"`;
  - a field it doesn't know, at any level. In a file with a newer minor version (`"1.3"`), it ignores that field instead and returns a warning in `SceneFile::warnings`, which `main` prints;
  - a field that appears twice in the same object, found with a nlohmann/json parser callback, because the library keeps the last copy without a word;
  - an `obj` path that is absolute (`/…`, `C:/…`) or holds a `..` folder;
  - a `name` that is not a string;
  - an integer field that is not a whole number. `4.0` is accepted: every number is a double.
- `Camera` refuses to look straight up or down, where a level screen has no meaning. Its screen is always level, with "up" towards `+y`.
- `ObjLoader` accepts negative indices: `-1` is the last vertex read.
- The demo scene moves to `assets/demo.json`, so that its models in `assets/models/` are below it.

## Status

Proposed

## Consequences

- A typo in a scene file stops the render with the field's name, instead of changing the image without a word.
- Scene files written for other groups' readers work here, and ours work there.
- Left out: the warning the RFC suggests (SHOULD) for an unknown OBJ line. Those lines are still ignored.
