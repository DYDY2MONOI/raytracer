/*
** EPITECH PROJECT, 2025
** header
** File description:
** primitive interface
*/

#ifndef IPRIMITIVE_HPP
#define IPRIMITIVE_HPP

#include "ray.hpp"
#include "vec3.hpp"

class IPrimitive {
public:
    virtual ~IPrimitive() = default;

    virtual bool intersect(const Ray& ray, float& tHit) const = 0;
    virtual Vec3 normalAt(const Vec3& p) const = 0;
    virtual Vec3 getColor() const = 0;
    virtual void translate(const Vec3& t) = 0;
    virtual void rotate(const Vec3& rotation_deg) = 0;
};

#endif /* !IPRIMITIVE_HPP */
