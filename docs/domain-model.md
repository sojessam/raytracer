# Domain model

This is the domain model as the code stands today. A `Sphere` has a `Material`. `Plane` and `Triangle` are the other shapes, and like `Sphere` each has a `Material`. All three are `Shape`s. A `Mesh` is a `Shape` too: a model made of many `Triangle`s. A `Scene` holds the shapes, together with the sun.

```mermaid
classDiagram
    class Scene {
        -Vector _toLight
        -double _ambient
        -vector~unique_ptr~Shape~~ _shapes
        +Scene(Vector toLight)
        +toLight() Vector
        +add(unique_ptr~Shape~ shape)
        +nearestHit(Ray ray) optional~Hit~
        +occluded(Ray ray) bool
    }

    class Shape {
        <<interface>>
        +hit(Ray ray) optional~Hit~
    }

    class Sphere {
        -Vector _center
        -double _radius
        -shared_ptr~Material~ _material
        +hit(Ray ray) optional~Hit~
    }

    class Plane {
        -Vector _point
        -Vector _normal
        -shared_ptr~Material~ _material
        +hit(Ray ray) optional~Hit~
    }

    class Triangle {
        -Vector _a
        -Vector _edge1
        -Vector _edge2
        -Vector _normal
        -shared_ptr~Material~ _material
        +hit(Ray ray) optional~Hit~
    }

    class Mesh {
        -vector~Triangle~ _triangles
        +size() size_t
        +hit(Ray ray) optional~Hit~
    }

    class Material {
        <<interface>>
        +shade(Hit hit, DirectionalLighting lighting) Colour
        +reflectivity() double
    }

    class Mirror {
        -double _reflectivity
        +shade(Hit hit, DirectionalLighting lighting) Colour
        +reflectivity() double
    }

    Scene "1" *-- "0..*" Shape : holds
    Shape <|.. Sphere
    Shape <|.. Plane
    Shape <|.. Triangle
    Shape <|.. Mesh
    Mesh "1" *-- "0..*" Triangle : made of
    Sphere "0..*" o-- "1" Material : has
    Plane "0..*" o-- "1" Material : has
    Triangle "0..*" o-- "1" Material : has
    Material <|.. Mirror
```

## Reading the figure

- **Scene** owns its shapes through `std::unique_ptr<Shape>`, which is why the figure uses composition (`*--`). It also keeps the sun, `_toLight`: the direction from a surface towards the light. The constructor normalises it, so it is always a unit vector. `nearestHit` asks every shape for its hit and keeps the one with the smallest `t`.
- **Shape** is the abstraction the scene works with. It has one method, and the contract is: return the nearest hit in front of the ray's origin, with `t > 0` and a unit normal, or nothing.
- **Sphere**, **Plane** and **Triangle** are the three kinds of shape. `Plane` normalises its normal in its constructor. `Triangle` keeps one corner and two edges, and computes its normal once, as `(b - a) x (c - a)`, so the order of the corners decides which side it faces. Its `hit` uses the Möller-Trumbore algorithm.
- **Mesh** owns its triangles and returns their nearest hit. `ObjLoader` builds it from an OBJ file. [ADR 0010](adr/0010-mesh-and-obj-loader.md)
- **Material** is held through `std::shared_ptr`, so one material can be shared by several shapes. `FlatShader` returns a constant colour, `LambertShader` handles local diffuse shading and can carry reflectivity, and `Mirror` represents a black reflective surface.
- "A shape *has* a material, it is not a kind of material" is an architecture decision: see [ADR 0006](adr/0006-shape-has-a-material.md).

## Around the model

None of these classes are in the figure, but they all work with it:

- `Ray` (origin, direction) is the input of `Shape::hit`.
- `Hit` (`t`, point, normal, material) is its output. It carries the material of the shape that was hit, so the caller can shade without knowing which shape it was.
- `ObjLoader` reads the `v` and `f` lines of an OBJ file into a `Mesh`, with one material for all its triangles.
- `SceneLoader` loads a JSON file into a scene, a camera and the rendering parameters. It resolves relative OBJ paths from the scene file directory and passes the mesh position to `ObjLoader`. [ADR 0012](adr/0012-json-scene-files.md)
- `Camera` defines the viewpoint and generates the primary ray through a pixel.
- `RayTracer` also asks the scene whether the sun is visible from a hit and passes the answer and ambient fraction to the material. [ADR 0011](adr/0011-directional-shadows.md)
- `RayTracer` renders an image by asking the camera for one primary ray per pixel. It finds the nearest hit with `Scene::nearestHit` and shades it using `Material::shade` and the scene's sun. For a reflective material, it traces the reflected ray and blends its colour with the local shade. The default limit is five bounces. [ADR 0009](adr/0009-mirrors-reflectivity.md)
