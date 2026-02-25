/*
** EPITECH PROJECT, 2025
** header
** File description:
** triangle
*/

#ifndef TRIANGLE_HPP
#define TRIANGLE_HPP

#include "vec3.hpp"
#include "ray.hpp"
#include "primitive.hpp"

class Triangle : public IPrimitive {
private:
    Vec3 v0, v1, v2;
    Vec3 normal;
    Vec3 color;

    void calculateNormal();

public:
    Triangle(const Vec3& p0, const Vec3& p1, const Vec3& p2, const Vec3& col_rgb255);

    bool intersect(const Ray &ray, float &tHit) const override;
    Vec3 normalAt(const Vec3& p) const override;
    Vec3 getColor() const override;
    void translate(const Vec3& t) override;
    void rotate(const Vec3& rotation_deg) override;

    Vec3 getV0() const { return v0; }
    Vec3 getV1() const { return v1; }
    Vec3 getV2() const { return v2; }
};

#endif /* !TRIANGLE_HPP */
