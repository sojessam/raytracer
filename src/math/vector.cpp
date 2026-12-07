#include "math/vector.hpp"

#include <cmath>

namespace raytracer {

Vector::Vector() : _x(0.0), _y(0.0), _z(0.0) {}

Vector::Vector(double x, double y, double z) : _x(x), _y(y), _z(z) {}

double Vector::x() const { return _x; }

double Vector::y() const { return _y; }

double Vector::z() const { return _z; }

Vector Vector::operator+(const Vector &other) const {
  return Vector(_x + other._x, _y + other._y, _z + other._z);
}

Vector Vector::operator-(const Vector &other) const {
  return Vector(_x - other._x, _y - other._y, _z - other._z);
}

Vector Vector::operator*(double scalar) const {
  return Vector(_x * scalar, _y * scalar, _z * scalar);
}

Vector Vector::operator*(const Vector &other) const {
  return Vector(_x * other._x, _y * other._y, _z * other._z);
}

double Vector::dot(const Vector &other) const {
  return _x * other._x + _y * other._y + _z * other._z;
}

Vector Vector::cross(const Vector &other) const {
  return Vector(_y * other._z - _z * other._y, _z * other._x - _x * other._z,
                _x * other._y - _y * other._x);
}

double Vector::length() const {
  return std::sqrt(dot(*this));
}

Vector Vector::normalised() const {
  return *this * (1.0 / length());
}

Vector Vector::reflected(const Vector &normal) const {
  return *this - normal * (2.0 * dot(normal));
}

Vector operator*(double scalar, const Vector &other) {
  return other * scalar;
}

} // namespace raytracer
