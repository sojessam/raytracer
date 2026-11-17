#pragma once

namespace raytracer {

class Vector {
public:
  // Constructors
  Vector();
  Vector(double x, double y, double z);

  // Getters (read-only access to encapsulated data)
  double getX() const;
  double getY() const;
  double getZ() const;

  // Operations
  Vector add(const Vector &other) const;
  Vector sub(const Vector &other) const;

private:
  // Encapsulated data members
  double m_x;
  double m_y;
  double m_z;
};

} // namespace raytracer
