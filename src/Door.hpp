#pragma once

#include <algorithm>
#include <utility>
#include <vector>

#include "Generator.hpp"
#include "WorldModule.hpp"

class Door : public WorldModule
{
    private:
        sf::Sprite sprite;
        sf::FloatRect closedBounds;
        std::vector<Generator*> generators;
    public:
        Door(sf::Vector2f position, sf::Texture& texture, sf::Vector2f size,
            std::vector<Generator*> powerSources)
            : sprite(texture), closedBounds(position.x, position.y, size.x, size.y),
              generators(std::move(powerSources))
        {
            sprite.setPosition(position);
            auto bounds = sprite.getLocalBounds();
            if (bounds.width > 0.f && bounds.height > 0.f)
            {
                float scale = std::min(size.x / bounds.width, size.y / bounds.height);
                sprite.setScale(scale, scale);
            }
        }
        sf::Vector2f getPosition() override { return sprite.getPosition(); }
        bool canInteract() override { return false; }
        void interact() override {}
        bool hasCollision() override
        {
            return generators.empty() || std::any_of(generators.begin(), generators.end(),
                [](Generator* generator) { return !generator->isOn(); });
        }
        sf::FloatRect getCollisionBounds() override { return closedBounds; }
        void draw(sf::RenderTarget& target) override
        {
            if (hasCollision())
                target.draw(sprite);
        }
};
