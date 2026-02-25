/*
** EPITECH PROJECT, 2025
** header
** File description:
** ray
*/

#ifndef LIGHT_HPP
#define LIGHT_HPP

#include "vec3.hpp"

class Light {
private:
    Vec3 direction;
    float ambient;
    float diffuse;
    
public:
    Light(const Vec3 &dir, float amb, float diff);
    Vec3 getDirection() const { return direction; }
    float getAmbient() const { return ambient; }
    float getDiffuse() const { return diffuse; }
};

#endif