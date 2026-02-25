/*
** EPITECH PROJECT, 2025
** header
** File description:
** config
*/

#ifndef CONFIG_HPP
#define CONFIG_HPP

#include <vector>
#include <string>
#include <memory>
#include "vec3.hpp"
#include "light.hpp"
#include "primitive.hpp"

class Config {
private:
    int width;
    int height;
    float fov;
    Vec3 camera_pos;
    Vec3 camera_rot_deg;
    std::vector<std::shared_ptr<IPrimitive>> primitives;
    Light light;

public:
    Config();
    bool parseConfig(const std::string &filename);

    int getWidth() const { return width; }
    int getHeight() const { return height; }
    float getFov() const { return fov; }
    Vec3 getCameraPos() const { return camera_pos; }
    Vec3 getCameraRot() const { return camera_rot_deg; }
    const std::vector<std::shared_ptr<IPrimitive>>& getPrimitives() const { return primitives; }
    const Light& getLight() const { return light; }
};

#endif /* !CONFIG_HPP */
