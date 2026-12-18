# Conformance

The conformance suite of [RFC 07](https://github.com/glassworks/raytracer-rfc/blob/main/rfc/07-acceptance.md): one folder per scene, with `scene.json`, its models, `expected.png` and a `README.md` that gives its check pixels.

| Scene | Where it comes from | Exact |
|---|---|---|
| `flat` | Written here: RFC 07's example, `expected.png` written directly | yes |
| `shadow`, `mirror`, `mesh`, `obj-forms` | The class RFC's [`conformance/`](https://github.com/glassworks/raytracer-rfc/tree/main/conformance), unchanged | no |
| `set-1` | The client's [`set-1/`](https://github.com/glassworks/raytracer-rfc/tree/main/client/set-1), unchanged | no |

Compare one image:

```bash
node conformance/compare.mjs <expected.png> <image.png> [--exact]
```

Render and compare every scene: `make conformance`. The tool needs Node.js 20 or later on the host, and nothing else.

`P_image`, `P_cell` and `Q` are not measured yet (RFC 07, 7.5): until they are, the tool prints the shares but applies only rules 1 and 2, and every rule with `--exact`.
