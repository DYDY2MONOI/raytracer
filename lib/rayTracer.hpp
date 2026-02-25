/*
** EPITECH PROJECT, 2025
** raytracer
** File description:
** rayTracer.hpp
*/

#include "math.hpp"

namespace RayTracer {
    class Ray {
        private:
            Math::Point3D origin;
            Math::Vector3D direction;
        public:
            Ray() = default;
            Ray(const Math::Point3D &origin, const Math::Vector3D &direction);
            ~Ray();
            const Math::Point3D &getOrigin() const;
            const Math::Vector3D &getDirection() const;
    };

    class Sphere {
        private:
            Math::Point3D center;
            float radius;
        public:
            Sphere() = default;
            Sphere(const Math::Point3D &center, float radius);
            ~Sphere();
            const Math::Point3D &getCenter() const;
            float getRadius() const;
            bool hits(const Ray &ray, float &t) const;
    };
}
