#include "net/render_job.hpp"

#include <algorithm>
#include <cstdio>
#include <stdexcept>

namespace raytracer {

RenderJob::RenderJob(unsigned int width, unsigned int height, unsigned int tileSize)
    : _width(width), _height(height),
      _rgb(static_cast<std::size_t>(width) * height * 3, '\0') {
  if (tileSize == 0) {
    throw std::invalid_argument("RenderJob tileSize must be at least 1");
  }
  for (unsigned int y = 0; y < height; y += tileSize) {
    for (unsigned int x = 0; x < width; x += tileSize) {
      char id[16];
      std::snprintf(id, sizeof id, "t-%04zu", _tiles.size() + 1);
      _tiles.push_back(
          {id, x, y, std::min(tileSize, width - x), std::min(tileSize, height - y)});
    }
  }
  _states.assign(_tiles.size(), State::Free);
  _remaining = _tiles.size();
}

std::optional<Tile> RenderJob::take() {
  const std::lock_guard lock(_mutex);
  const auto free = std::find(_states.begin(), _states.end(), State::Free);
  if (_stopped || free == _states.end()) {
    return std::nullopt;
  }
  *free = State::Given;
  return _tiles[static_cast<std::size_t>(free - _states.begin())];
}

void RenderJob::release(const Tile &tile) {
  const std::lock_guard lock(_mutex);
  State &state = _states[index(tile)];
  if (state == State::Given) {
    state = State::Free;
  }
}

bool RenderJob::complete(const Tile &tile, const std::string &rgb) {
  const std::lock_guard lock(_mutex);
  State &state = _states[index(tile)];
  if (state == State::Complete) {
    return false;
  }
  for (unsigned int row = 0; row < tile.height; ++row) {
    const std::size_t from = static_cast<std::size_t>(row) * tile.width * 3;
    const std::size_t to = ((static_cast<std::size_t>(tile.y) + row) * _width + tile.x) * 3;
    _rgb.replace(to, tile.width * 3, rgb, from, tile.width * 3);
  }
  state = State::Complete;
  --_remaining;
  return true;
}

void RenderJob::stop() {
  const std::lock_guard lock(_mutex);
  _stopped = true;
}

const std::vector<Tile> &RenderJob::tiles() const { return _tiles; }

bool RenderJob::finished() const {
  const std::lock_guard lock(_mutex);
  return _remaining == 0;
}

bool RenderJob::over() const {
  const std::lock_guard lock(_mutex);
  return _remaining == 0 || _stopped;
}

Image RenderJob::image() const {
  const std::lock_guard lock(_mutex);
  // byte / 255 turns back into the same byte through toByte, for all 256.
  const auto colour = [](char byte) { return static_cast<unsigned char>(byte) / 255.0; };
  Image image(_width, _height);
  for (unsigned int y = 0; y < _height; ++y) {
    for (unsigned int x = 0; x < _width; ++x) {
      const std::size_t at = (static_cast<std::size_t>(y) * _width + x) * 3;
      image.setPixel(x, y, Colour(colour(_rgb[at]), colour(_rgb[at + 1]), colour(_rgb[at + 2])));
    }
  }
  return image;
}

std::size_t RenderJob::index(const Tile &tile) const {
  const auto found = std::find_if(_tiles.begin(), _tiles.end(),
                                  [&tile](const Tile &own) { return own.id == tile.id; });
  if (found == _tiles.end()) {
    throw std::invalid_argument("RenderJob has no tile " + tile.id);
  }
  return static_cast<std::size_t>(found - _tiles.begin());
}

} // namespace raytracer
