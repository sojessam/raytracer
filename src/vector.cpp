#include "vector.hpp"

namespace raytracer {

Vector::Vector() : m_x(0.0), m_y(0.0), m_z(0.0) {}

Vector::Vector(double x, double y, double z) : m_x(x), m_y(y), m_z(z) {}

double Vector::getX() const { return m_x; }

double Vector::getY() const { return m_y; }

double Vector::getZ() const { return m_z; }

Vector Vector::add(const Vector &other) const {
  return Vector(m_x + other.m_x, m_y + other.m_y, m_z + other.m_z);
}

Vector Vector::sub(const Vector &other) const {
  return Vector(m_x - other.m_x, m_y - other.m_y, m_z - other.m_z);
}

} // namespace raytracer
