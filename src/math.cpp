/*
** EPITECH PROJECT, 2025
** raytracer
** File description:
** vector.cpp
*/

#include "../lib/math.hpp"
#include <cmath>
#include <stdexcept>

Math::Vector3D::Vector3D()
    : x(0), y(0), z(0)
{
}

Math::Vector3D::Vector3D(float x, float y, float z)
    : x(x), y(y), z(z)
{
}

Math::Vector3D::~Vector3D()
{
}

float Math::Vector3D::length() const
{
    return std::sqrt(x * x + y * y + z * z);
}

Math::Vector3D Math::Vector3D::operator+(const Vector3D &other) const
{
    return Vector3D(x + other.x, y + other.y, z + other.z);
}

Math::Vector3D Math::Vector3D::operator+=(const Vector3D &other) const
{
    return Vector3D(x + other.x, y + other.y, z + other.z);
}


Math::Vector3D Math::Vector3D::operator-(const Vector3D &other) const
{
    return Vector3D(x - other.x, y - other.y, z - other.z);
}

Math::Vector3D Math::Vector3D::operator-=(const Vector3D &other) const
{
    return Vector3D(x - other.x, y - other.y, z - other.z);
}

Math::Vector3D Math::Vector3D::operator*(const Vector3D &other) const
{
    return Vector3D(x * other.x, y * other.y, z * other.z);
}

Math::Vector3D Math::Vector3D::operator*=(const Vector3D &other) const
{
    return Vector3D(x * other.x, y * other.y, z * other.z);
}

Math::Vector3D Math::Vector3D::operator/(const Vector3D &other) const
{
    if (other.x == 0 || other.y == 0 || other.z == 0) {
        throw std::invalid_argument("Division by zero");
    }
    return Vector3D(x / other.x, y / other.y, z / other.z);
}

Math::Vector3D Math::Vector3D::operator/=(const Vector3D &other) const
{
    if (other.x == 0 || other.y == 0 || other.z == 0) {
        throw std::invalid_argument("Division by zero");
    }
    return Vector3D(x / other.x, y / other.y, z / other.z);
}

Math::Vector3D Math::Vector3D::operator*(float scalar) const
{
    return Vector3D(x * scalar, y * scalar, z * scalar);
}

Math::Vector3D Math::Vector3D::operator*=(float scalar) const
{
    return Vector3D(x * scalar, y * scalar, z * scalar);
}

Math::Vector3D Math::Vector3D::operator/=(float scalar) const
{
    if (scalar == 0) {
        throw std::invalid_argument("Division by zero");
    }
    return Vector3D(x / scalar, y / scalar, z / scalar);
}

Math::Vector3D Math::Vector3D::operator*(float scalar) const
{
    return Vector3D(x * scalar, y * scalar, z * scalar);
}

Math::Vector3D Math::Vector3D::operator/(float scalar) const
{
    if (scalar == 0) {
        throw std::invalid_argument("Division by zero");
    }
    return Vector3D(x / scalar, y / scalar, z / scalar);
}

Math::Point3D::Point3D()
    : x(0), y(0), z(0)
{
}

Math::Point3D::Point3D(float x, float y, float z)
    : x(x), y(y), z(z)
{
}

Math::Point3D::~Point3D()
{
}

Math::Point3D Math::Point3D::operator+(const Vector3D &other) const
{
    return Point3D(x + other.getX(), y + other.getY(), z + other.getZ());
}

Math::Point3D Math::Point3D::operator+=(const Vector3D &other) const
{
    return Point3D(x + other.getX(), y + other.getY(), z + other.getZ());
}

Math::Point3D Math::Point3D::operator-(const Vector3D &other) const
{
    return Point3D(x - other.getX(), y - other.getY(), z - other.getZ());
}

Math::Point3D Math::Point3D::operator-=(const Vector3D &other) const
{
    return Point3D(x - other.getX(), y - other.getY(), z - other.getZ());
}
