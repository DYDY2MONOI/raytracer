/*
** EPITECH PROJECT, 2025
** header
** File description:
** sphere
*/

#ifndef SPHERE_HPP
#define SPHERE_HPP

#include "vec3.hpp"
#include "ray.hpp"
#include "primitive.hpp"

class Sphere : public IPrimitive {
private:
    Vec3 center;
    float radius;
    Vec3 color;

public:
    Sphere(const Vec3& c, float r, const Vec3& col_rgb255);
    bool intersect(const Ray &ray, float &t) const override;
    Vec3 normalAt(const Vec3& p) const override;
    Vec3 getColor() const override;
    void translate(const Vec3& t) override;
    void rotate(const Vec3& rotation_deg) override;
    Vec3 getCenter() const { return center; }
    float getRadius() const { return radius; }
};

#endif /* !SPHERE_HPP */
