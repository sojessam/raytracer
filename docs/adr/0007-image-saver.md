# 7. Image output via ImageSaver and PngSaver

## Context

The ray tracer renders an in-memory image buffer (`Image`). We need to save rendered frames to disk as standard PNG files so they can be viewed and verified.

Putting file saving code directly into `Image` (such as `image.save("out.png")`) mixes in-memory pixel storage with file system operations and image compression libraries.

We want to separate storing pixels from saving them to disk, and support PNG output without adding heavy system dependencies.

## Decision

We decouple image storage from file export by introducing an abstract **`ImageSaver`** interface:
```cpp
virtual void save(const Image &image, const std::string &filepath) = 0;
```

We implement **`PngSaver`** using **LodePNG**, fetched via CMake `FetchContent`. The `lodepng.h` header is kept private inside `src/io/png_saver.cpp`.

## Status

Proposed

## Consequences

- `Image` only manages pixel data in memory and knows nothing about files or compression formats.
- New formats (like PPM or OpenEXR) can be added by implementing `ImageSaver` without changing `Image`.
- Third-party library headers are not exposed in our public headers.
- Adds an abstraction interface for saving files.
- Fetching and compiling LodePNG adds a small download and compile step to the CMake build.

## Left out for now

- **Streaming or progressive image writing.** Worth it if memory limits prevent keeping the full image in RAM.
- **Additional image formats (PPM, JPEG, HDR).** Worth it when we need uncompressed raw dumps or high-dynamic-range exports.
