/*
** EPITECH PROJECT, 2025
** header
** File description:
** sphere
*/

#include "../lib/sphere.hpp"
#include <cmath>
#include <iostream>

#ifndef M_PI
    #define M_PI 3.14159265358979323846
#endif

const float EPSILON_SPHERE = 1e-4f;

Sphere::Sphere(const Vec3& c, float r, const Vec3& col_rgb255)
    : center(c), radius(r), color(col_rgb255.x / 255.0f, col_rgb255.y / 255.0f, col_rgb255.z / 255.0f) {
}

bool Sphere::intersect(const Ray &ray, float &t) const {
    Vec3 oc = ray.origin - center;
    float a = ray.direction.dot(ray.direction);
    float half_b = oc.dot(ray.direction);
    float c_discriminant = oc.dot(oc) - radius * radius;
    float discriminant = half_b * half_b - a * c_discriminant;

    if (discriminant < 0) return false;

    float sqrt_disc = std::sqrt(discriminant);
    float t0 = (-half_b - sqrt_disc) / a;
    float t1 = (-half_b + sqrt_disc) / a;

    if (t0 > EPSILON_SPHERE && (t0 < t1 || t1 <= EPSILON_SPHERE)) {
        t = t0;
        return true;
    }
    if (t1 > EPSILON_SPHERE) {
        t = t1;
        return true;
    }
    return false;
}

Vec3 Sphere::normalAt(const Vec3& p) const {
    return (p - center).normalize();
}

Vec3 Sphere::getColor() const {
    return color;
}

void Sphere::translate(const Vec3& t) {
    center = center + t;
}

void Sphere::rotate(const Vec3& rotation_deg) {
    float rad_x = rotation_deg.x * M_PI / 180.0f;
    float rad_y = rotation_deg.y * M_PI / 180.0f;
    float rad_z = rotation_deg.z * M_PI / 180.0f;

    Vec3 current_center = center;
    if (rad_x != 0.0f) current_center = current_center.rotateX(rad_x);
    if (rad_y != 0.0f) current_center = current_center.rotateY(rad_y);
    if (rad_z != 0.0f) current_center = current_center.rotateZ(rad_z);
    center = current_center;
}
