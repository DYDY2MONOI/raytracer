/*
** EPITECH PROJECT, 2025
** source
** File description:
** triangle
*/

#include "../lib/triangle.hpp"
#include <cmath>
#include <limits>

#ifndef M_PI
    #define M_PI 3.14159265358979323846
#endif

const float TRIANGLE_EPSILON = 1e-6f;

Triangle::Triangle(const Vec3& p0, const Vec3& p1, const Vec3& p2, const Vec3& col_rgb255)
    : v0(p0), v1(p1), v2(p2), color(col_rgb255.x / 255.0f, col_rgb255.y / 255.0f, col_rgb255.z / 255.0f) {
    calculateNormal();
}

void Triangle::calculateNormal() {
    Vec3 edge1 = v1 - v0;
    Vec3 edge2 = v2 - v0;
    normal = edge1.cross(edge2).normalize();
    if (normal.x == 0 && normal.y == 0 && normal.z == 0) {
        normal = Vec3(0, 0, 1);
    }
}

bool Triangle::intersect(const Ray &ray, float &tHit) const {
    Vec3 edge1 = v1 - v0;
    Vec3 edge2 = v2 - v0;
    Vec3 ray_cross_e2 = ray.direction.cross(edge2);
    float det = edge1.dot(ray_cross_e2);

    if (det > -TRIANGLE_EPSILON && det < TRIANGLE_EPSILON) {
        return false;
    }

    float invDet = 1.0f / det;
    Vec3 s = ray.origin - v0;
    float u = invDet * s.dot(ray_cross_e2);

    if (u < 0.0f || u > 1.0f) {
        return false;
    }

    Vec3 s_cross_e1 = s.cross(edge1);
    float v = invDet * ray.direction.dot(s_cross_e1);

    if (v < 0.0f || u + v > 1.0f) {
        return false;
    }

    float t = invDet * edge2.dot(s_cross_e1);

    if (t > TRIANGLE_EPSILON) {
        tHit = t;
        return true;
    } else {
        return false;
    }
}

Vec3 Triangle::normalAt(const Vec3& p) const {
    (void)p;
    return normal;
}

Vec3 Triangle::getColor() const {
    return color;
}

void Triangle::translate(const Vec3& t) {
    v0 = v0 + t;
    v1 = v1 + t;
    v2 = v2 + t;
}

void Triangle::rotate(const Vec3& rotation_deg) {
    float rad_x = rotation_deg.x * M_PI / 180.0f;
    float rad_y = rotation_deg.y * M_PI / 180.0f;
    float rad_z = rotation_deg.z * M_PI / 180.0f;

    if (rad_x != 0.0f) { v0 = v0.rotateX(rad_x); v1 = v1.rotateX(rad_x); v2 = v2.rotateX(rad_x); }
    if (rad_y != 0.0f) { v0 = v0.rotateY(rad_y); v1 = v1.rotateY(rad_y); v2 = v2.rotateY(rad_y); }
    if (rad_z != 0.0f) { v0 = v0.rotateZ(rad_z); v1 = v1.rotateZ(rad_z); v2 = v2.rotateZ(rad_z); }

    calculateNormal();
}
