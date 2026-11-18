#include "render/colour.hpp"

namespace raytracer {

Colour::Colour() : _r(0.0), _g(0.0), _b(0.0) {}

Colour::Colour(double r, double g, double b) : _r(r), _g(g), _b(b) {}

double Colour::r() const {
  return _r;
}

double Colour::g() const {
  return _g;
}

double Colour::b() const {
  return _b;
}

} // namespace raytracer
