#pragma once

#include "WorldModule.hpp"

class Door : public WorldModule
{
    private:
        sf::Sprite sprite;
        sf::FloatRect closedBounds;
        bool isOpen = false;
    public:
        Door(sf::Vector2f position, sf::Texture& texture, float tileSize)
            : closedBounds(position.x, position.y, tileSize, tileSize)
        {
            sprite.setTexture(texture);
            sprite.setPosition(position);
            auto bounds = sprite.getLocalBounds();
            if (bounds.height > 0.f)
            {
                const float scale = tileSize / bounds.height;
                sprite.setScale(scale, scale);
            }
        }
        sf::Vector2f getPosition() override { return sprite.getPosition(); }
        bool canInteract() override { return false; }
        void interact() override {}
        bool hasCollision() override { return !isOpen; }
        sf::FloatRect getCollisionBounds() override { return closedBounds; }
        void open() { isOpen = true; }
        void draw(sf::RenderTarget& target) override
        {
            if (!isOpen)
                target.draw(sprite);
        }
};
