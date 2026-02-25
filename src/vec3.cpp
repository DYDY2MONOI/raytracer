/*
** EPITECH PROJECT, 2025
** header
** File description:
** boostrap
*/

#include "../lib/vec3.hpp"
#include <cmath>

#ifndef M_PI
    #define M_PI 3.14159265358979323846
#endif

Vec3::Vec3(float x, float y, float z) : x(x), y(y), z(z) {}

Vec3 Vec3::operator+(const Vec3 &v) const {
    return Vec3(x + v.x, y + v.y, z + v.z);
}

Vec3 Vec3::operator-(const Vec3 &v) const {
    return Vec3(x - v.x, y - v.y, z - v.z);
}

Vec3 Vec3::operator*(float f) const {
    return Vec3(x * f, y * f, z * f);
}

Vec3 Vec3::operator/(float f) const {
    return Vec3(x / f, y / f, z / f);
}

Vec3 Vec3::operator-() const {
    return Vec3(-x, -y, -z);
}

Vec3 Vec3::normalize() const {
    float norm = std::sqrt(x * x + y * y + z * z);
    if (norm == 0) return Vec3(0, 0, 0);
    return *this / norm;
}

float Vec3::dot(const Vec3 &v) const {
    return x * v.x + y * v.y + z * v.z;
}

Vec3 Vec3::cross(const Vec3 &v) const {
    return Vec3(y * v.z - z * v.y,
                z * v.x - x * v.z,
                x * v.y - y * v.x);
}

Vec3 Vec3::rotateX(float angle_rad) const {
    float cos_a = std::cos(angle_rad);
    float sin_a = std::sin(angle_rad);
    return Vec3(x,
                y * cos_a - z * sin_a,
                y * sin_a + z * cos_a);
}

Vec3 Vec3::rotateY(float angle_rad) const {
    float cos_a = std::cos(angle_rad);
    float sin_a = std::sin(angle_rad);
    return Vec3(x * cos_a + z * sin_a,
                y,
                -x * sin_a + z * cos_a);
}

Vec3 Vec3::rotateZ(float angle_rad) const {
    float cos_a = std::cos(angle_rad);
    float sin_a = std::sin(angle_rad);
    return Vec3(x * cos_a - y * sin_a,
                x * sin_a + y * cos_a,
                z);
}
