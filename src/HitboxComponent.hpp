#pragma once

#include <SFML/Graphics.hpp>

class HitboxComponent
{
    private:
        sf::Vector2f size;
        sf::Vector2f offset;
    public:
        HitboxComponent(sf::Vector2f size, sf::Vector2f offset) : size(size), offset(offset) {}
        
        sf::FloatRect getBounds(sf::Vector2f position)
        {
            return 
            {
                position.x + offset.x,
                position.y + offset.y,
                size.x,
                size.y
            };
        }
};