#include "net/render_job.hpp"
#include "render/colour.hpp"

#include <catch2/catch_test_macros.hpp>

#include <set>
#include <string>

using raytracer::RenderJob;
using raytracer::Tile;

TEST_CASE("RenderJob cuts the image into tiles of at most 64 by 64", "[net]") {
  RenderJob job(130, 70);
  std::set<std::string> ids;
  unsigned int pixels = 0;

  while (const auto tile = job.take()) {
    REQUIRE(tile->width <= 64);
    REQUIRE(tile->height <= 64);
    REQUIRE(tile->x + tile->width <= 130);
    REQUIRE(tile->y + tile->height <= 70);
    ids.insert(tile->id);
    pixels += tile->width * tile->height;
  }

  REQUIRE(ids.size() == 6);
  REQUIRE(ids.contains("t-0001"));
  REQUIRE(pixels == 130 * 70);
}

TEST_CASE("RenderJob gives a released tile again, the same id", "[net]") {
  RenderJob job(2, 1, 1);
  const Tile first = *job.take();
  const Tile second = *job.take();
  REQUIRE_FALSE(job.take().has_value());

  job.release(first);

  REQUIRE(job.take()->id == first.id);
  REQUIRE(first.id != second.id);
}

TEST_CASE("RenderJob places the first result of a tile only", "[net]") {
  RenderJob job(2, 2, 1);
  const Tile topRight = [&] {
    job.take();
    return *job.take();
  }();
  REQUIRE(topRight.x == 1);
  REQUIRE(topRight.y == 0);

  REQUIRE(job.complete(topRight, "\x01\x02\xff"));
  REQUIRE_FALSE(job.complete(topRight, "\x09\x09\x09"));
  job.release(topRight);

  const auto pixel = job.image().pixel(1, 0);
  REQUIRE(raytracer::toByte(pixel.r()) == 1);
  REQUIRE(raytracer::toByte(pixel.g()) == 2);
  REQUIRE(raytracer::toByte(pixel.b()) == 255);
  REQUIRE_FALSE(job.finished());
}

TEST_CASE("RenderJob is finished when every tile is complete", "[net]") {
  RenderJob job(3, 1, 2);
  while (const auto tile = job.take()) {
    job.complete(*tile, std::string(tile->width * tile->height * 3, '\x80'));
  }

  REQUIRE(job.finished());
  REQUIRE(raytracer::toByte(job.image().pixel(2, 0).r()) == 0x80);
}

TEST_CASE("RenderJob keeps every byte through its image", "[net]") {
  RenderJob job(256, 1, 256);
  std::string rgb;
  for (int value = 0; value < 256; ++value) {
    rgb += std::string(3, static_cast<char>(value));
  }
  job.complete(*job.take(), rgb);

  const auto image = job.image();
  for (unsigned int value = 0; value < 256; ++value) {
    CHECK(raytracer::toByte(image.pixel(value, 0).r()) == value);
  }
}

TEST_CASE("RenderJob gives no tile once stopped, and is over", "[net]") {
  RenderJob job(2, 1, 1);
  REQUIRE_FALSE(job.over());

  job.stop();

  REQUIRE_FALSE(job.take().has_value());
  REQUIRE(job.over());
  REQUIRE_FALSE(job.finished());
  REQUIRE(job.tiles().size() == 2);
}
