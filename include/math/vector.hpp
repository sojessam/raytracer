#pragma once

namespace raytracer {

class Vector {
public:
  // Constructors
  Vector();
  Vector(double x, double y, double z);

  // Accessors (read-only access to encapsulated data)
  double x() const;
  double y() const;
  double z() const;

  // Operations
  Vector add(const Vector &other) const;
  Vector sub(const Vector &other) const;

private:
  // Encapsulated data members
  double _x;
  double _y;
  double _z;
};

} // namespace raytracer
