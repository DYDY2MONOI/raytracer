/*
** EPITECH PROJECT, 2025
** header
** File description:
** ray
*/

#ifndef RAY_HPP
#define RAY_HPP

#include "vec3.hpp"

class Ray {
public:
    Vec3 origin;
    Vec3 direction;
    
    Ray(const Vec3 &o, const Vec3 &d);
};

#endif