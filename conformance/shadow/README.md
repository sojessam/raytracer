# shadow

A matte green ball on a matte grey floor, `reflections` 0. It tests lighting, `ambient` and the shadow.

Check pixels (column, row, counted from the top-left, starting at 0):

| Pixel | What | Bytes | How |
|---|---|---|---|
| 160, 20 | Sky | (114, 158, 216) | 255 × (0.45, 0.62, 0.85), truncated |
| 20, 170 | Lit floor | (109, 109, 109) | 0.5 × (0.1 + 0.7605) = 0.4303, × 255 = 109.7 |
| 189, 129 | Floor in shadow | (12, 12, 12) | 0.5 × 0.1 = 0.05, × 255 = 12.75 |

N · L on the floor: N = (0, 1, 0), L = (−1, 1.5, −0.8) / √3.89, so N · L = 1.5 / 1.9723 = 0.7605.
