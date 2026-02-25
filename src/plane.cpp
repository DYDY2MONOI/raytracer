/*
** EPITECH PROJECT, 2025
** raytracer
** File description:
** plane.cpp
*/

#include "../lib/plane.hpp"
#include <cmath>

#ifndef M_PI
    #define M_PI 3.14159265358979323846
#endif

const float EPSILON_PLANE = 1e-6f;

Plane::Plane(const Vec3& n, const Vec3& p, const Vec3& col_rgb255)
    : normal(n.normalize()), point(p), color(col_rgb255.x/255.0f, col_rgb255.y/255.0f, col_rgb255.z/255.0f)
{
}

bool Plane::intersect(const Ray &ray, float &t) const
{
    float denom = normal.dot(ray.direction);
    if (std::abs(denom) > EPSILON_PLANE) {
        Vec3 p0l0 = point - ray.origin;
        t = p0l0.dot(normal) / denom;
        return (t >= EPSILON_PLANE);
    }
    return false;
}

Vec3 Plane::normalAt(const Vec3& p_intersect) const
{
    (void)p_intersect;
    return normal;
}

Vec3 Plane::getColor() const
{
    return color;
}

void Plane::translate(const Vec3& t) {
    point = point + t;
}

void Plane::rotate(const Vec3& rotation_deg) {
    float rad_x = rotation_deg.x * M_PI / 180.0f;
    float rad_y = rotation_deg.y * M_PI / 180.0f;
    float rad_z = rotation_deg.z * M_PI / 180.0f;

    Vec3 new_normal = normal;
    if (rad_x != 0.0f) new_normal = new_normal.rotateX(rad_x);
    if (rad_y != 0.0f) new_normal = new_normal.rotateY(rad_y);
    if (rad_z != 0.0f) new_normal = new_normal.rotateZ(rad_z);
    this->normal = new_normal.normalize();

    Vec3 new_point = point;
    if (rad_x != 0.0f) new_point = new_point.rotateX(rad_x);
    if (rad_y != 0.0f) new_point = new_point.rotateY(rad_y);
    if (rad_z != 0.0f) new_point = new_point.rotateZ(rad_z);
    this->point = new_point;
}
