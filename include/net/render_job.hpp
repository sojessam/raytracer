#pragma once

#include "render/image.hpp"

#include <cstddef>
#include <mutex>
#include <optional>
#include <string>
#include <vector>

namespace raytracer {

// A rectangle of the image, named by its id (RFC 04). Pixel (0, 0) is the top left.
struct Tile {
  std::string id;
  unsigned int x;
  unsigned int y;
  unsigned int width;
  unsigned int height;
};

// The tiles of one render and their pixels. Every worker's session shares it:
// each method may be called from any thread.
class RenderJob {
public:
  // Cuts the image into tiles of at most tileSize by tileSize pixels.
  RenderJob(unsigned int width, unsigned int height, unsigned int tileSize = 64);

  // A tile nobody has, which is now given out; nothing if there is none or
  // the job is stopped.
  std::optional<Tile> take();
  // Gives a tile back to take again, unless it is complete.
  void release(const Tile &tile);
  // Places a tile's pixels, width * height * 3 bytes of RGB, rows from the
  // top. The first result completes the tile: a later one changes nothing,
  // and gets false.
  bool complete(const Tile &tile, const std::string &rgb);
  // Ends the render before it is finished: sessions then close (RFC 06).
  void stop();

  const std::vector<Tile> &tiles() const;
  bool finished() const;
  // Finished or stopped: nothing more to serve.
  bool over() const;
  Image image() const;

private:
  enum class State { Free, Given, Complete };

  std::size_t index(const Tile &tile) const;

  mutable std::mutex _mutex;
  unsigned int _width;
  unsigned int _height;
  std::vector<Tile> _tiles;
  std::vector<State> _states;
  std::size_t _remaining;
  bool _stopped = false;
  std::string _rgb;
};

} // namespace raytracer
