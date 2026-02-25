/*
** EPITECH PROJECT, 2025
** header
** File description:
** boostrap
*/

#ifndef VEC3_HPP
#define VEC3_HPP

class Vec3 {
public:
    float x, y, z;

    Vec3(float x = 0, float y = 0, float z = 0);
    Vec3 operator+(const Vec3 &v) const;
    Vec3 operator-(const Vec3 &v) const;
    Vec3 operator*(float f) const;
    Vec3 operator/(float f) const;
    Vec3 operator-() const;

    Vec3 normalize() const;
    float dot(const Vec3 &v) const;
    Vec3 cross(const Vec3 &v) const;

    Vec3 rotateX(float angle_rad) const;
    Vec3 rotateY(float angle_rad) const;
    Vec3 rotateZ(float angle_rad) const;
};

#endif /* !VEC3_HPP */
