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

private:
  double _r;
  double _g;
  double _b;
};

} // namespace raytracer
