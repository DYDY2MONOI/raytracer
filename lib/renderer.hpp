/*
** EPITECH PROJECT, 2025
** header
** File description:
** renderer
*/

#ifndef RENDERER_HPP
#define RENDERER_HPP

#include "vec3.hpp"
#include "ray.hpp"
#include "light.hpp"
#include "config.hpp"
#include "primitive.hpp"
#include <vector>
#include <limits>
#include <memory>

class Renderer {
private:
    const float RENDERER_EPSILON = 1e-4f;
    const float INF = std::numeric_limits<float>::infinity();

    Vec3 trace(const Ray &ray,
               const std::vector<std::shared_ptr<IPrimitive>> &primitives,
               const Light &light,
               int depth) const;

    Vec3 reflect(const Vec3 &incident, const Vec3 &normal) const;
    Vec3 applyCameraRotation(const Vec3& dir, const Vec3& cam_rotation_deg) const;

public:
    Renderer() = default;
    void render(const Config &config) const;
    std::vector<Vec3> renderToBuffer(const Config& config) const;
};

#endif /* !RENDERER_HPP */
