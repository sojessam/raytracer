# mirror

The same ball, polished this time, on a polished floor (both reflectivity 0.5), `reflections` 1. It tests reflections and the bounce limit: the floor shows the ball, and the ball shows the floor, but not the floor's reflection.

Check pixels:

| Pixel | What | Bytes | How |
|---|---|---|---|
| 160, 20 | Sky | (114, 158, 216) | 255 × (0.45, 0.62, 0.85), truncated |
| 20, 170 | Lit floor, reflecting the sky | (167, 188, 218) | 0.4303 + 0.5 × (0.45, 0.62, 0.85) = (0.6553, 0.7403, 0.8553) |
| 189, 129 | Floor in shadow, reflecting the sky | (70, 91, 121) | 0.05 + 0.5 × (0.45, 0.62, 0.85) = (0.275, 0.36, 0.475) |

With `reflections` 0 the floor would stay (109, 109, 109) and (12, 12, 12), as in `shadow`. With `reflections` 2 or more, 6,530 pixels change: a renderer that ignores the limit fails.
