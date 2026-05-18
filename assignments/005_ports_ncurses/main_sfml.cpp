#include "LocalGameApp.hpp"
#include "SfmlInput.hpp"
#include "SfmlRenderer.hpp"

#include <SFML/Graphics.hpp>

#include <array>
#include <cstdlib>
#include <filesystem>
#include <iostream>
#include <optional>
#include <string>

namespace {

constexpr int WINDOW_WIDTH = 640;
constexpr int WINDOW_HEIGHT = 700;
constexpr int TICK_RATE = 20;

std::optional<std::string> find_font_path() {
    if (const char* env_path = std::getenv("TETRIS005_FONT")) {
        if (std::filesystem::exists(env_path)) {
            return std::string(env_path);
        }
    }

    constexpr std::array candidates = {
        "/usr/share/fonts/truetype/dejavu/DejaVuSans.ttf",
        "/usr/share/fonts/truetype/liberation2/LiberationSans-Regular.ttf",
        "/System/Library/Fonts/Supplemental/Arial.ttf",
        "/System/Library/Fonts/Supplemental/Helvetica.ttf",
        "/Library/Fonts/Arial.ttf",
        "C:/Windows/Fonts/arial.ttf",
        "C:/Windows/Fonts/consola.ttf",
        "C:/msys64/ucrt64/share/fonts/TTF/DejaVuSans.ttf",
    };

    for (const char* path : candidates) {
        if (std::filesystem::exists(path)) {
            return std::string(path);
        }
    }
    return std::nullopt;
}

}  // namespace

int main() {
    sf::RenderWindow window(sf::VideoMode({WINDOW_WIDTH, WINDOW_HEIGHT}), "2026 Tetris v2 - Assignment 005");
    window.setFramerateLimit(60);

    const auto font_path = find_font_path();
    if (!font_path) {
        std::cerr << "No usable font found. Set TETRIS005_FONT to a .ttf font path.\n";
        return 2;
    }

    SfmlRenderer renderer(window, *font_path);
    if (!renderer.initialize()) {
        std::cerr << "Failed to load font: " << *font_path << '\n';
        return 2;
    }
    SfmlInput input(window);
    LocalGameApp app(GameCore(888), renderer, input, TICK_RATE);
    while (window.isOpen()) {
        app.singleTick();
        sf::sleep(sf::milliseconds(1000 / TICK_RATE));
    }
    return 0;
}
