#include "render/colour.hpp"

#include <algorithm>

namespace raytracer {

Colour::Colour() : _r(0.0), _g(0.0), _b(0.0) {}

Colour::Colour(double r, double g, double b) : _r(r), _g(g), _b(b) {}

double Colour::r() const { return _r; }

double Colour::g() const { return _g; }

double Colour::b() const { return _b; }

Colour Colour::operator*(double scalar) const {
  return Colour(_r * scalar, _g * scalar, _b * scalar);
}

Colour Colour::operator*(const Colour &other) const {
  return Colour(_r * other._r, _g * other._g, _b * other._b);
}

Colour Colour::operator+(const Colour &other) const {
  return Colour(_r + other._r, _g + other._g, _b + other._b);
}

Colour operator*(double scalar, const Colour &colour) {
  return colour * scalar;
}

unsigned char toByte(double component) {
  return static_cast<unsigned char>(std::clamp(component, 0.0, 1.0) * 255.0);
}

} // namespace raytracer
