#pragma once
#include "../handbook/StudyGuide.hpp"
#include "Layout.hpp"
#include "Playback.hpp"
#include <sstream>

namespace ui {
inline void drawGuide(sf::RenderWindow& window, const sf::Font& font,
                      const majorana::study::Guide& guide) {
    const sf::Color mint(78, 225, 199), gold(255, 190, 92), muted(178, 199, 223);
    const auto size = window.getSize();
    const float width = std::clamp(760.f * size.x / std::max(1u, size.y), 620.f, 1100.f);
    window.clear({13, 22, 40});
    fit(window, {0, 0, width, 760}, {0, 0, float(size.x), float(size.y)});
    auto label = [&](float x, float y, std::string_view value, unsigned pixels, sf::Color color) {
        sf::Text text(utf8(std::string(value)), font, pixels);
        text.setFillColor(color);
        text.setPosition(x, y);
        window.draw(text);
    };
    auto paragraph = [&](float y, std::string_view value) {
        std::istringstream input{std::string(value)};
        std::string line, word;
        sf::Text measure("", font, 18);
        while (input >> word) {
            auto next = line.empty() ? word : line + " " + word;
            measure.setString(utf8(next));
            if (measure.getLocalBounds().width > width - 72) {
                label(36, y, line, 18, muted);
                line = word;
                y += 26;
            } else
                line = next;
        }
        label(36, y, line, 18, muted);
        return y + 26;
    };
    label(36, 24, "MAJORANALAB   /   FIELD NOTES", 15, mint);
    label(width - 225, 24, "F1   Back to demo", 16, gold);
    fittedText(window, font, std::string(guide.title), 36, 58, width - 72, 30, sf::Color::White);
    float y = 118;
    for (auto& row : guide.parameters) {
        sf::RectangleShape bg({width - 72, 40});
        bg.setPosition(36, y);
        bg.setFillColor({25, 41, 66});
        window.draw(bg);
        label(48, y + 8, row.symbol, 17, mint);
        fittedText(window, font, std::string(row.meaning), 155, y + 8, width - 342, 17,
                   sf::Color::White);
        label(width - 175, y + 8, row.unit, 17, muted);
        y += 44;
    }
    fittedText(window, font, std::string(guide.equation), 36, y + 20, width - 72, 20, gold);
    y = paragraph(y + 62, guide.explanation);
    label(36, y + 22, "TRY IT", 17, mint);
    paragraph(y + 55, guide.experiment);
    window.display();
}
} // namespace ui
