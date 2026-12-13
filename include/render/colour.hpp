#pragma once

namespace raytracer {

class Colour {
public:
  // Constructors
  Colour();
  Colour(double r, double g, double b);

  // Accessors
  double r() const;
  double g() const;
  double b() const;

  // Operators
  Colour operator*(double scalar) const;
  Colour operator*(const Colour &other) const;
  Colour operator+(const Colour &other) const;

private:
  double _r;
  double _g;
  double _b;
};

// Non-member operator for scalar * Colour
Colour operator*(double scalar, const Colour &colour);

// Turns one component of a pixel's final colour into a byte (RFC 02, 2.3):
// clamp to [0, 1], scale by 255, then truncate. No rounding, no gamma.
unsigned char toByte(double component);

} // namespace raytracer
