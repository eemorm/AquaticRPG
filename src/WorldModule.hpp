#pragma once

#include <SFML/Graphics.hpp>

class WorldModule
{
    public:
        virtual ~WorldModule() = default;

        virtual sf::Vector2f getPosition() = 0;
        virtual bool canInteract() { return true; }
        virtual void interact() = 0;
        virtual void draw(sf::RenderTarget& target) = 0;
        virtual bool hasCollision() { return false; }
        virtual sf::FloatRect getCollisionBounds() { return {}; }
};
