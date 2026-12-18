# set-1

The client's set 1: a gold monkey's head between a polished teal ball and a red cube, on a polished grey floor. Not *exact*.

`scene.json` is the client's `set.json`, `expected.png` is the client's `set.png`, and `models/` holds the client's OBJ files, all copied byte for byte from [`client/set-1/`](https://github.com/glassworks/raytracer-rfc/tree/main/client/set-1). The client's images are right by definition and MUST NOT be changed (RFC 07, 7.4).

Check pixels (RFC 07, Examples):

| Pixel | What | Bytes | How |
|---|---|---|---|
| 0, 0 | Sky | (114, 158, 216) | 255 × (0.45, 0.62, 0.85), truncated |
| 0, 1079 | Lit floor | (144, 157, 174) | read from `set.png`, computed with part 02 |
