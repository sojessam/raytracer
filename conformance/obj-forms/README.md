# obj-forms

One green, matte model, `models/forms.obj`, in front of the sky, `reflections` 0. It tests the parts of OBJ that part 01 requires and that the client's models don't use: the four face forms `i`, `i/t`, `i//n` and `i/t/n`, a negative index, and a face of 5 vertices cut as a fan. Not *exact*.

The model is six flat shapes in the plane z = 0, placed at z = 5, all facing the camera:

| | Left | Middle | Right |
|---|---|---|---|
| Top | `f 1 2 3` | `f 4/1 5/2 6/3` | `f 7//1 8//1 9//1` |
| Bottom | `f 10/1/1 11/2/1 12/3/1` | `f -3 -2 -1` | `f 16/1/1 17/2/1 18/3/1 19/4/1 20/5/1` |

- The `vt` and `vn` indices never equal the vertex indices. A reader that takes the wrong number of `i/t`, `i//n` or `i/t/n` draws another shape, or a flat triangle, and the right shape is missing.
- `f -3 -2 -1` names vertices 13, 14 and 15: it counts back from the last vertex read *before that line*. More vertices follow it in the file, so a reader that counts back from the end of the file draws vertices 18, 19 and 20 instead.
- The pentagon is cut as part 01 says: (16, 17, 18), (16, 18, 19), (16, 19, 20). It has one check pixel in each triangle, so a reader that keeps only the first 3 or 4 vertices of a face misses one.
- The shapes are all in one plane, so none of them shades another. The image has two colours: the sky and the lit green.

Check pixels:

At z = 5 the camera sees 12 × 6.75 units, 320 / 12 pixels per unit. A point (x, y) of the model is in column ⌊160 + x × 320 / 12⌋ and row ⌊90 − y × 320 / 12⌋. Each check pixel is the centroid of a triangle, at least 10 pixels from its edges.

Every lit point has N = (0, 0, −1) and N · L = 0.8 / 1.9723 = 0.4056, so its colour is (0.3, 0.75, 0.4) × (0.1 + 0.4056) = (0.3, 0.75, 0.4) × 0.5056. × 255, this gives 38.68, 96.70 and 51.57, truncated to (38, 96, 51).

| Pixel | What | Bytes | How |
|---|---|---|---|
| 160, 5 | Sky, above the shapes | (114, 158, 216) | 255 × (0.45, 0.62, 0.85), truncated |
| 160, 90 | Sky, between the two rows | (114, 158, 216) | as above |
| 53, 51 | `f i`, centroid (−4, 1.433) | (38, 96, 51) | lit, as above |
| 160, 51 | `f i/t`, centroid (0, 1.433) | (38, 96, 51) | lit |
| 266, 51 | `f i//n`, centroid (4, 1.433) | (38, 96, 51) | lit |
| 53, 142 | `f i/t/n`, centroid (−4, −1.967) | (38, 96, 51) | lit |
| 160, 142 | `f -3 -2 -1`, centroid (0, −1.967) | (38, 96, 51) | lit |
| 284, 130 | Pentagon (16, 17, 18), centroid (4.667, −1.5) | (38, 96, 51) | lit |
| 266, 143 | Pentagon (16, 18, 19), centroid (4, −2) | (38, 96, 51) | lit |
| 248, 130 | Pentagon (16, 19, 20), centroid (3.333, −1.5) | (38, 96, 51) | lit |

What a wrong reader gets on these pixels (sky instead of green):

| Reader | Check pixels that show the sky |
|---|---|
| takes the last number of `i/t`, `i//n`, `i/t/n` | `i/t`, `i//n`, `i/t/n`, the three of the pentagon |
| takes the `t` of `i/t`, `i/t/n` | `i/t/n`, the three of the pentagon |
| counts a negative index back from the end of the file | `f -3 -2 -1` |
| counts a negative index back one too far (vertices 12, 13, 14) | `f -3 -2 -1` |
| keeps the first 3 vertices of a face | pentagon (16, 18, 19) and (16, 19, 20) |
| keeps the first 4 vertices of a face | pentagon (16, 19, 20) |

A reader that refuses `i/t`, `i//n`, a negative index or a pentagon refuses the scene, and has no image.
