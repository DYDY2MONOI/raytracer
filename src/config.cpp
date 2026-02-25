/*
** EPITECH PROJECT, 2025
** header
** File description:
** config parser
*/

#include "../lib/config.hpp"
#include "../lib/sphere.hpp"
#include "../lib/plane.hpp"
#include "../lib/triangle.hpp"
#include <fstream>
#include <sstream>
#include <regex>
#include <iostream>
#include <memory>

float parseFloatOrDefault(const std::string& input, const std::regex& rgx, float defaultValue, const std::string& fieldNameForLog = "") {
    std::smatch match;
    if (std::regex_search(input, match, rgx) && match.size() > 1) {
        try {
            return std::stof(match[1].str());
        } catch (const std::exception& e) {
            if (!fieldNameForLog.empty()) {
            }
        }
    } else {
        if (!fieldNameForLog.empty() && !input.empty()) {
        }
    }
    return defaultValue;
}

Vec3 parseVec3GenericFromLineBlock(const std::string& line, const std::string& block_name_regex_str, const Vec3& default_val) {
    Vec3 result = default_val;
    std::regex block_rgx(block_name_regex_str + " *:? *\\{([^}]*)\\}");
    std::smatch block_match;

    if (std::regex_search(line, block_match, block_rgx) && block_match.size() > 1) {
        std::string content = block_match[1].str();
        result.x = parseFloatOrDefault(content, std::regex("x *= *([+-]?[0-9]*\\.?[0-9]+(?:[eE][+-]?[0-9]+)?)"), default_val.x, block_name_regex_str + ".x");
        result.y = parseFloatOrDefault(content, std::regex("y *= *([+-]?[0-9]*\\.?[0-9]+(?:[eE][+-]?[0-9]+)?)"), default_val.y, block_name_regex_str + ".y");
        result.z = parseFloatOrDefault(content, std::regex("z *= *([+-]?[0-9]*\\.?[0-9]+(?:[eE][+-]?[0-9]+)?)"), default_val.z, block_name_regex_str + ".z");
    } else {
    }
    return result;
}

Vec3 extractVec3Block(std::ifstream &file, std::string &current_line_in_out, const std::string& block_name_regex_str, const Vec3& default_val) {
    Vec3 vec = default_val;
    std::string block_content;
    bool in_block = false;
    std::string line_iterator = current_line_in_out;
    bool block_found_on_first_line = false;

    std::regex block_start_rgx(block_name_regex_str + " *:? *\\{");
    if (std::regex_search(line_iterator, block_start_rgx)) {
        in_block = true;
        block_found_on_first_line = true;
        size_t brace_pos = line_iterator.find("{");
        if (brace_pos != std::string::npos) {
            block_content += line_iterator.substr(brace_pos + 1);
        }
    } else {
        std::regex block_name_only_rgx("^\\s*" + block_name_regex_str + "\\s*");
        if (std::regex_search(line_iterator, block_name_only_rgx)) {
            if (std::getline(file, line_iterator)) {
                current_line_in_out = line_iterator;
                line_iterator = std::regex_replace(line_iterator, std::regex("^\\s+|\\s+$"), "");
                if (line_iterator.rfind("{", 0) == 0) {
                    in_block = true;
                    block_content += line_iterator.substr(1);
                } else {
                }
            } else {
            }
        }
    }

    if (in_block) {
        while (block_content.find("}") == std::string::npos) {
            if (!std::getline(file, line_iterator)) {
                break;
            }
            current_line_in_out = line_iterator;
            block_content += std::regex_replace(line_iterator, std::regex("^\\s+|\\s+$"), "");
        }
        size_t closing_brace_pos = block_content.find("}");
        if (closing_brace_pos != std::string::npos) {
            block_content = block_content.substr(0, closing_brace_pos);
        } else {
        }

        vec.x = parseFloatOrDefault(block_content, std::regex("x *= *([+-]?[0-9]*\\.?[0-9]+(?:[eE][+-]?[0-9]+)?)"), default_val.x, block_name_regex_str + ".x");
        vec.y = parseFloatOrDefault(block_content, std::regex("y *= *([+-]?[0-9]*\\.?[0-9]+(?:[eE][+-]?[0-9]+)?)"), default_val.y, block_name_regex_str + ".y");
        vec.z = parseFloatOrDefault(block_content, std::regex("z *= *([+-]?[0-9]*\\.?[0-9]+(?:[eE][+-]?[0-9]+)?)"), default_val.z, block_name_regex_str + ".z");
    }
    return vec;
}

Config::Config()
    : width(800), height(600), fov(72.0f),
      camera_pos(Vec3(0, 0, 10)), camera_rot_deg(Vec3(0, 0, 0)),
      light(Light(Vec3(0, -1, -1).normalize(), 0.2f, 0.8f)) {}

bool Config::parseConfig(const std::string &filename) {
    std::ifstream file(filename);
    if (!file.is_open()) {
        std::cerr << "Error: Cannot open config file: " << filename << std::endl;
        return false;
    }

    std::string line;
    std::string current_section_name;
    std::string current_primitive_type;
    bool in_primitive_list = false;

    Vec3 temp_light_dir = Vec3(0, -1, -1).normalize();
    float temp_ambient = 0.2f, temp_diffuse = 0.8f;

    int line_number = 0;
    while (std::getline(file, line)) {
        line_number++;
        std::string original_line_for_multiline_func = line;
        std::string trimmed_line = std::regex_replace(line, std::regex("^\\s+|\\s+$"), "");

        if (trimmed_line.empty() || trimmed_line[0] == '#')
            continue;

        if (trimmed_line.rfind("camera:", 0) == 0) {
            current_section_name = "camera";
            continue;
        }
        if (trimmed_line.rfind("primitives:", 0) == 0) {
            current_section_name = "primitives";
            continue;
        }
        if (trimmed_line.rfind("lights:", 0) == 0) {
            current_section_name = "lights";
            continue;
        }

        if (current_section_name == "camera") {
        } else if (current_section_name == "lights") {
        } else if (current_section_name == "primitives") {
            if (trimmed_line.rfind("spheres", 0) == 0 && trimmed_line.find("{") != std::string::npos && !in_primitive_list) {
                current_primitive_type = "spheres";
                in_primitive_list = true;
                continue;
            } else if (trimmed_line.rfind("planes", 0) == 0 && trimmed_line.find("{") != std::string::npos && !in_primitive_list) {
                current_primitive_type = "planes";
                in_primitive_list = true;
                continue;
            } else if (trimmed_line.rfind("triangles", 0) == 0 && trimmed_line.find("{") != std::string::npos && !in_primitive_list) {
                current_primitive_type = "triangles";
                in_primitive_list = true;
                continue;
            }

            if (in_primitive_list) {
                if (trimmed_line.rfind("};", 0) == 0) {
                    in_primitive_list = false;
                    current_primitive_type = "";
                    continue;
                }
                if (trimmed_line.rfind("{", 0) == 0) {
                    std::string primitive_data = trimmed_line;

                    Vec3 prim_color_rgb(128, 128, 128);
                    Vec3 prim_translate(0, 0, 0), prim_rotate_deg(0, 0, 0);

                    std::smatch color_block_match_prim;
                    std::regex color_block_rgx_prim("color *:? *\\{([^}]*)\\}");
                    if (std::regex_search(primitive_data, color_block_match_prim, color_block_rgx_prim) && color_block_match_prim.size() > 1) {
                        std::string color_content = color_block_match_prim[1].str();
                        prim_color_rgb.x = parseFloatOrDefault(color_content, std::regex("r *= *([+-]?[0-9]+)"), 128.0f, "color.r");
                        prim_color_rgb.y = parseFloatOrDefault(color_content, std::regex("g *= *([+-]?[0-9]+)"), 128.0f, "color.g");
                        prim_color_rgb.z = parseFloatOrDefault(color_content, std::regex("b *= *([+-]?[0-9]+)"), 128.0f, "color.b");
                    }

                    prim_translate = parseVec3GenericFromLineBlock(primitive_data, "translate", Vec3(0, 0, 0));
                    prim_rotate_deg = parseVec3GenericFromLineBlock(primitive_data, "rotate", Vec3(0, 0, 0));

                    std::shared_ptr<IPrimitive> new_primitive = nullptr;

                    if (current_primitive_type == "spheres") {
                        Vec3 prim_pos(0, 0, 0);
                        float prim_radius = 1.0f;
                        prim_pos.x = parseFloatOrDefault(primitive_data, std::regex("x *= *([+-]?[0-9]*\\.?[0-9]+(?:[eE][+-]?[0-9]+)?)"), 0.0f, "sphere.x");
                        prim_pos.y = parseFloatOrDefault(primitive_data, std::regex("y *= *([+-]?[0-9]*\\.?[0-9]+(?:[eE][+-]?[0-9]+)?)"), 0.0f, "sphere.y");
                        prim_pos.z = parseFloatOrDefault(primitive_data, std::regex("z *= *([+-]?[0-9]*\\.?[0-9]+(?:[eE][+-]?[0-9]+)?)"), 0.0f, "sphere.z");
                        prim_radius = parseFloatOrDefault(primitive_data, std::regex("r *= *([+-]?[0-9]*\\.?[0-9]+(?:[eE][+-]?[0-9]+)?)"), 1.0f, "sphere.r");
                        new_primitive = std::make_shared<Sphere>(prim_pos, prim_radius, prim_color_rgb);
                    } else if (current_primitive_type == "planes") {
                        Vec3 plane_normal_vec(0, 1, 0), plane_point_vec(0, 0, 0);
                        plane_normal_vec = parseVec3GenericFromLineBlock(primitive_data, "normal", Vec3(0, 1, 0));
                        plane_point_vec = parseVec3GenericFromLineBlock(primitive_data, "point", Vec3(0, 0, 0));
                        new_primitive = std::make_shared<Plane>(plane_normal_vec.normalize(), plane_point_vec, prim_color_rgb);
                    } else if (current_primitive_type == "triangles") {
                        Vec3 v0(0, 0, 0), v1(1, 0, 0), v2(0, 1, 0);
                        v0 = parseVec3GenericFromLineBlock(primitive_data, "v0", v0);
                        v1 = parseVec3GenericFromLineBlock(primitive_data, "v1", v1);
                        v2 = parseVec3GenericFromLineBlock(primitive_data, "v2", v2);
                        new_primitive = std::make_shared<Triangle>(v0, v1, v2, prim_color_rgb);
                    }

                    if (new_primitive) {
                        new_primitive->translate(prim_translate);
                        new_primitive->rotate(prim_rotate_deg);
                        primitives.push_back(new_primitive);
                    }
                }
            }
        }
    }
    file.close();
    light = Light(temp_light_dir.normalize(), temp_ambient, temp_diffuse);
    return true;
}
