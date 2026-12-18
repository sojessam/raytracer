# mesh

The client's `cube.obj` (6 squares, so 12 triangles), red and matte, on a matte grey floor, `reflections` 0. The camera is a bit higher, at y = 2, so the top of the cube shows. It tests reading an OBJ file, triangles and their normals.

In this copy of `cube.obj`, the corners of the front face are in reverse order, so its normal points away from the camera. A correct renderer turns the normal towards the ray and gives the same image. A renderer that skips back faces, or doesn't turn the normal, is wrong on the front face.

Check pixels:

| Pixel | What | Bytes | How |
|---|---|---|---|
| 160, 20 | Sky | (114, 158, 216) | 255 × (0.45, 0.62, 0.85), truncated |
| 20, 170 | Lit floor | (109, 109, 109) | as in `shadow` |
| 162, 119 | Front of the cube | (116, 15, 12) | N = (0, 0, −1), N · L = 0.8 / 1.9723 = 0.4056; (0.9, 0.12, 0.1) × 0.5056 |
| 162, 112 | Top of the cube | (197, 26, 21) | N = (0, 1, 0), N · L = 0.7605; (0.9, 0.12, 0.1) × 0.8605 |
| 215, 145 | Cube's shadow on the floor | (12, 12, 12) | as in `shadow` |

The front of the cube is the same red as in the client's `set.png`.
