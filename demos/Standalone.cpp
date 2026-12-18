#include <SFML/Graphics.hpp>
#include <cstdlib>
#include <iostream>
#include <string_view>

int standalone(int (&page)(sf::RenderWindow&, std::string_view)) {
    if (!std::getenv("DISPLAY")) {
        std::cerr << "A graphical display is required. Run inside X11 or XWayland.\n";
        return 1;
    }
    try {
        sf::RenderWindow window(sf::VideoMode(1280, 800), "MajoranaLab");
        window.setFramerateLimit(60);
        return page(window, {});
    } catch (const std::exception& e) {
        std::cerr << e.what() << '\n';
        return 1;
    }
}
