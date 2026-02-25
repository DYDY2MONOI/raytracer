/*
** EPITECH PROJECT, 2025
** raytracer
** File description:
** plane.hpp
*/

#ifndef PLANE_HPP_
#define PLANE_HPP_

#include "ray.hpp"
#include "vec3.hpp"
#include "primitive.hpp"

class Plane : public IPrimitive {
private:
    Vec3 normal;
    Vec3 point;
    Vec3 color;

public:
    Plane(const Vec3& n, const Vec3& p, const Vec3& col_rgb255);
    bool intersect(const Ray &ray, float &t) const override;
    Vec3 normalAt(const Vec3& p) const override;
    Vec3 getColor() const override;
    void translate(const Vec3& t) override;
    void rotate(const Vec3& rotation_deg) override;

    Vec3 getNormalVec() const { return normal; }
    Vec3 getPoint() const { return point; }
};

#endif /* !PLANE_HPP_ */
