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

} // namespace raytracer
