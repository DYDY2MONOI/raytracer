/*
** EPITECH PROJECT, 2025
** header
** File description:
** renderer
*/

#include "../lib/renderer.hpp"
#include <fstream>
#include <cmath>
#include <algorithm>
#include <vector>
#include <iostream>
#include <memory>

#ifndef M_PI
    #define M_PI 3.14159265358979323846
#endif

const int MAX_TRACE_DEPTH = 3;

Vec3 Renderer::applyCameraRotation(const Vec3& dir, const Vec3& cam_rotation_deg) const {
    Vec3 rotated_dir = dir;
    float rad_x = cam_rotation_deg.x * M_PI / 180.0f;
    float rad_y = cam_rotation_deg.y * M_PI / 180.0f;
    float rad_z = cam_rotation_deg.z * M_PI / 180.0f;

    if (rad_x != 0.0f) rotated_dir = rotated_dir.rotateX(rad_x);
    if (rad_y != 0.0f) rotated_dir = rotated_dir.rotateY(rad_y);
    if (rad_z != 0.0f) rotated_dir = rotated_dir.rotateZ(rad_z);
    return rotated_dir.normalize();
}

Vec3 Renderer::trace(const Ray& ray,
                     const std::vector<std::shared_ptr<IPrimitive>>& all_primitives,
                     const Light& light,
                     int depth) const {
    if (depth > MAX_TRACE_DEPTH) {
        return Vec3(0,0,0);
    }

    float t_min = INF;
    const IPrimitive* hit_primitive_ptr = nullptr;

    for (const auto& primitive_sp : all_primitives) {
        float t_intersect;
        if (primitive_sp->intersect(ray, t_intersect) && t_intersect < t_min) {
            t_min = t_intersect;
            hit_primitive_ptr = primitive_sp.get();
        }
    }

    if (!hit_primitive_ptr) {
        return Vec3(0.1f, 0.1f, 0.15f);
    }

    Vec3 hit_point = ray.origin + ray.direction * t_min;
    Vec3 hit_normal = hit_primitive_ptr->normalAt(hit_point);
    Vec3 base_color = hit_primitive_ptr->getColor();

    bool in_shadow = false;
    Vec3 shadow_ray_origin = hit_point + hit_normal * RENDERER_EPSILON;
    Vec3 shadow_ray_dir = -light.getDirection().normalize();
    Ray shadow_ray(shadow_ray_origin, shadow_ray_dir);

    for (const auto& primitive_sp : all_primitives) {
        float t_shadow;
        if (primitive_sp.get() != hit_primitive_ptr) {
            if (primitive_sp->intersect(shadow_ray, t_shadow) && t_shadow > RENDERER_EPSILON) {
                in_shadow = true;
                break;
            }
        }
    }

    Vec3 ambient_color = base_color * light.getAmbient();
    Vec3 diffuse_color = Vec3(0,0,0);
    Vec3 specular_color = Vec3(0,0,0);

    if (!in_shadow) {
        Vec3 light_dir_to_hit = -light.getDirection().normalize();
        float NdotL = std::max(0.0f, hit_normal.dot(light_dir_to_hit));
        diffuse_color = base_color * NdotL * light.getDiffuse();

        if (NdotL > 0) {
            Vec3 view_dir = (ray.origin - hit_point).normalize();
            Vec3 reflect_dir = reflect(light_dir_to_hit, hit_normal);
            float shininess = 32.0f;
            float spec_intensity_factor = 0.5f;
            Vec3 light_specular_color = Vec3(1,1,1);

            float spec_angle = std::max(0.0f, view_dir.dot(reflect_dir));
            float specular_amount = std::pow(spec_angle, shininess);
            specular_color = light_specular_color * specular_amount * spec_intensity_factor;
        }
    }

    Vec3 final_color = ambient_color + diffuse_color + specular_color;

    final_color.x = std::min(1.0f, std::max(0.0f, final_color.x));
    final_color.y = std::min(1.0f, std::max(0.0f, final_color.y));
    final_color.z = std::min(1.0f, std::max(0.0f, final_color.z));

    return final_color;
}

Vec3 Renderer::reflect(const Vec3 &incident, const Vec3 &normal) const {
    return incident - normal * 2.0f * incident.dot(normal);
}

void Renderer::render(const Config &config) const {
    std::vector<Vec3> framebuffer = renderToBuffer(config);

    std::ofstream ofs("output.ppm", std::ios::binary);
    if (!ofs) {
        std::cerr << "Error: Could not open output.ppm for writing." << std::endl;
        return;
    }
    ofs << "P6\n" << config.getWidth() << " " << config.getHeight() << "\n255\n";
    for (const Vec3 &c : framebuffer) {
        ofs << static_cast<unsigned char>(std::min(1.0f, c.x) * 255.0f)
            << static_cast<unsigned char>(std::min(1.0f, c.y) * 255.0f)
            << static_cast<unsigned char>(std::min(1.0f, c.z) * 255.0f);
    }
    ofs.close();
    std::cout << "Raytracing complete. Output written to output.ppm" << std::endl;
}

std::vector<Vec3> Renderer::renderToBuffer(const Config& config) const {
    int width = config.getWidth();
    int height = config.getHeight();
    std::vector<Vec3> framebuffer(width * height);

    float aspect_ratio = static_cast<float>(width) / static_cast<float>(height);
    float fov_rad = config.getFov() * M_PI / 180.0f;
    float tan_half_fov = std::tan(fov_rad / 2.0f);

    Vec3 camera_pos = config.getCameraPos();
    Vec3 camera_rot = config.getCameraRot();
    const auto& all_primitives = config.getPrimitives();
    const Light& light = config.getLight();

    for (int j = 0; j < height; ++j) {
        for (int i = 0; i < width; ++i) {
            float Px_ndc = (2.0f * (i + 0.5f) / width - 1.0f);
            float Py_ndc = (1.0f - 2.0f * (j + 0.5f) / height);

            float x_cam_space = Px_ndc * aspect_ratio * tan_half_fov;
            float y_cam_space = Py_ndc * tan_half_fov;
            Vec3 dir_cam_space = Vec3(x_cam_space, y_cam_space, -1.0f).normalize();

            Vec3 final_dir = applyCameraRotation(dir_cam_space, camera_rot);

            Ray ray(camera_pos, final_dir);
            framebuffer[i + j * width] = trace(ray, all_primitives, light, 0);
        }
    }
    return framebuffer;
}
