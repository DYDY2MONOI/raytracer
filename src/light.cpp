/*
** EPITECH PROJECT, 2025
** header
** File description:
** ray
*/

#include "../lib/light.hpp"

Light::Light(const Vec3 &dir, float amb, float diff)
    : direction(dir.normalize()), ambient(amb), diffuse(diff) {}
