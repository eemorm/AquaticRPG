#pragma once

#include <SFML/Graphics.hpp>

struct UITheme
{
    sf::Font& font;
    sf::Color textColor = sf::Color::White;
    sf::Color panelColor{16, 24, 32};
    sf::Color buttonColor{32, 40, 48};
    sf::Color borderColor = sf::Color::White;
    sf::Color progressColor{84, 200, 180};
    unsigned int characterSize = 18;
    float borderThickness = 1.f;
    sf::Color backgroundColor{16, 24, 32};
    sf::Color accentColor = sf::Color::White;
};
