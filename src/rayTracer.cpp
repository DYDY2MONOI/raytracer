/*
** EPITECH PROJECT, 2025
** raytracer
** File description:
** rayTracer.cpp
*/

#include "../lib/rayTracer.hpp"
#include <cmath>

RayTracer::Ray::Ray()
    : origin(Math::Point3D()), direction(Math::Vector3D())
{
}

RayTracer::Ray::Ray(const Math::Point3D &origin, const Math::Vector3D &direction)
    : origin(origin), direction(direction)
{
}

RayTracer::Ray::~Ray()
{
}

const Math::Point3D &RayTracer::Ray::getOrigin() const
{
    return origin;
}

const Math::Vector3D &RayTracer::Ray::getDirection() const
{
    return direction;
}

RayTracer::Sphere::Sphere()
    : center(Math::Point3D()), radius(0)
{
}

RayTracer::Sphere::Sphere(const Math::Point3D &center, float radius)
    : center(center), radius(radius)
{
}

RayTracer::Sphere::~Sphere()
{
}

const Math::Point3D &RayTracer::Sphere::getCenter() const
{
    return center;
}

float RayTracer::Sphere::getRadius() const
{
    return radius;
}

bool RayTracer::Sphere::hits(const Ray &ray, float &t) const
{
    Math::Vector3D oc = ray.getOrigin() - center;
    float a = ray.getDirection().length();
    float b = 2.0f * oc.length();
    float c = oc.length() - radius * radius;
    float discriminant = b * b - 4 * a * c;

    if (discriminant < 0) {
        return false;
    } else {
        t = (-b - std::sqrt(discriminant)) / (2.0f * a);
        return true;
    }
}
