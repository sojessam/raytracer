# 8. JPEG output via JpegSaver and stb_image_write

## Context

The screening room's preview tool only opens JPEG files, so the ray tracer must save its image as a JPEG.

[ADR 0007](0007-image-saver.md) already gives us the `ImageSaver` interface, so a new format is a new class. What we need to choose is the library that does the JPEG encoding. LodePNG, our PNG library, only writes PNG.

We compared these options:

| Option | Licence | Integration | Writes JPEG | Decodes JPEG (for tests) | Notes |
|---|---|---|---|---|---|
| **stb_image_write** (nothings/stb) | Public domain or MIT | One header, no build step | Yes (baseline) | Yes, with `stb_image.h` from the same repository | Also writes PNG, BMP, TGA, HDR. Widely used. Was one of the PNG candidates. |
| libjpeg-turbo | BSD / IJG | System package or a full CMake build (NASM for SIMD) | Yes | Yes | The industry standard and the fastest, but a heavy dependency with a verbose C API (`setjmp` error handling). |
| TooJpeg | zlib | One `.cpp` file | Yes | No | Encoder only: tests would need a second library to read the file back. |
| jpeg-compressor (jpge/jpgd) | Public domain | Two `.cpp` files | Yes | Yes | Small, but few updates and fewer users. |
| Our own encoder | — | — | — | — | DCT, quantisation and Huffman coding: hundreds of lines to write and maintain, for no gain. |

## Decision

We implement **`JpegSaver`** (an `ImageSaver`) with **stb_image_write**, fetched with CMake `FetchContent` and pinned to commit `6b5799b`.

- `stb_image_write.h` is included only in `src/io/jpeg_saver.cpp`, like `lodepng.h` in `png_saver.cpp`.
- The test reads the file back with `stb_image.h`, from the same repository, so there is no second dependency.
- The JPEG quality is fixed at 90: good enough for a preview, and there is no need yet to change it.

## Status

Proposed

## Consequences

- JPEG support is new code only: `Image`, `ImageSaver` and `PngSaver` do not change.
- One header-only dependency, with no build step and a permissive licence.
- We now have two image libraries (LodePNG and stb).
- stb's JPEG encoder is baseline only (no progressive JPEG) and slower than libjpeg-turbo. That is fine for one frame at a time.

## Left out for now

- **Configurable JPEG quality.** Worth it when artists need smaller previews or final frames need higher quality.
- **Replacing LodePNG with stb_image_write for PNG too.** It would leave one image library, but it changes code that works. Worth it if we have a reason to touch `PngSaver`.
- **libjpeg-turbo.** Worth it if JPEG encoding shows up in profiles of the render farm.
