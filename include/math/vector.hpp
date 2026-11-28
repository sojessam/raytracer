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

  // Operators
  Vector operator+(const Vector &other) const;
  Vector operator-(const Vector &other) const;
  Vector operator*(double scalar) const;
  Vector operator*(const Vector &other) const;

  // Methods
  double dot(const Vector &other) const;
  Vector cross(const Vector &other) const;
  double length() const;
  Vector normalised() const;

private:
  // Encapsulated data members
  double _x;
  double _y;
  double _z;
};

// Non-member operator for scalar * Vector (e.g., 2.0 * v)
Vector operator*(double scalar, const Vector &other);

} // namespace raytracer
