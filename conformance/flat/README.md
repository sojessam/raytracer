# flat

No objects, `background` `(0.5, 0.25, 0.75)`, `reflections` 0. It tests part 02's byte rule alone: no intersection, so no edge and no floating-point excuse. **Exact**: compare with `--exact`, no pixel may differ.

`expected.png` is written directly, one colour for every pixel (RFC 07, 7.4). No renderer makes it.

Check pixels:

| Pixel | What | Bytes | How |
|---|---|---|---|
| 0, 0 | Sky | (127, 63, 191) | 255 × (0.5, 0.25, 0.75) = (127.5, 63.75, 191.25), truncated |
| 319, 179 | Sky | (127, 63, 191) | as above |

A renderer that rounds gives (128, 64, 191), and fails.
