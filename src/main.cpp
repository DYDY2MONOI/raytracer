/*
** EPITECH PROJECT, 2025
** header
** File description:
** main raytracer
*/

#include "../lib/config.hpp"
#include "../lib/renderer.hpp"
#include "../lib/vec3.hpp"
#include <iostream>
#include <vector>
#include <SFML/Graphics.hpp>

int main(int argc, char* argv[]) {
    if (argc < 2) {
        std::cerr << "Usage: " << argv[0] << " <config_file>" << std::endl;
        return 84;
    }

    Config config;
    if (!config.parseConfig(argv[1])) {
        std::cerr << "Error parsing config file." << std::endl;
        return 84;
    }

    Renderer renderer;
    renderer.render(config);

    sf::RenderWindow window(sf::VideoMode(config.getWidth(), config.getHeight()), "Raytracer Preview - T3 Chat");
    sf::Image image;
    image.create(config.getWidth(), config.getHeight(), sf::Color::Black);

    std::vector<Vec3> framebuffer = renderer.renderToBuffer(config);

    for (unsigned int y = 0; y < config.getHeight(); ++y) {
        for (unsigned int x = 0; x < config.getWidth(); ++x) {
            const Vec3& pixel_color_float = framebuffer[y * config.getWidth() + x];
            sf::Color sfml_color(
                static_cast<sf::Uint8>(std::min(1.0f, std::max(0.0f, pixel_color_float.x)) * 255.0f),
                static_cast<sf::Uint8>(std::min(1.0f, std::max(0.0f, pixel_color_float.y)) * 255.0f),
                static_cast<sf::Uint8>(std::min(1.0f, std::max(0.0f, pixel_color_float.z)) * 255.0f)
            );
            image.setPixel(x, y, sfml_color);
        }
    }

    sf::Texture texture;
    if (!texture.loadFromImage(image)) {
        std::cerr << "Error loading texture from image for SFML display." << std::endl;
    }
    sf::Sprite sprite(texture);

    while (window.isOpen()) {
        sf::Event event;
        while (window.pollEvent(event)) {
            if (event.type == sf::Event::Closed)
                window.close();
            if (event.type == sf::Event::KeyPressed && event.key.code == sf::Keyboard::Escape)
                window.close();
        }
        window.clear();
        window.draw(sprite);
        window.display();
    }

    return 0;
}
