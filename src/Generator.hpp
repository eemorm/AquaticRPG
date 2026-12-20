#pragma once

#include <vector>
#include <algorithm>
#include <SFML/Graphics.hpp>

#include "WorldModule.hpp"

class Generator : public WorldModule
{
    private:
        bool isActive = false;
        sf::Sprite sprite;
    public:
        Generator(sf::Vector2f p, sf::Texture& t, float size)
            : sprite(t)
        {
            sprite.setPosition(p);
            const auto bounds = sprite.getLocalBounds();
            if (bounds.width > 0.f && bounds.height > 0.f)
                sprite.setScale(size / bounds.width, size / bounds.height);
        }
        bool getIsActive() { return isActive; }
        sf::Vector2f getPosition() override
        {
            const auto bounds = getCollisionBounds();
            return {bounds.left + bounds.width / 2.f, bounds.top + bounds.height / 2.f};
        }
        bool hasCollision() override { return true; }
        sf::FloatRect getCollisionBounds() override { return sprite.getGlobalBounds(); }
        void interact() override
        {
            isActive = true;
            sprite.setColor(sf::Color(130, 255, 130));
        }
        void draw(sf::RenderTarget& target) override { target.draw(sprite); }
};

class GeneratorGroup
{
    private:
        std::vector<Generator*> generators;
    public:
        GeneratorGroup(const std::vector<Generator*>& g) : generators(g) {}
        bool areAllGeneratorsOn()
        {
            return !generators.empty() && std::all_of(
                generators.begin(),
                generators.end(),
                [](Generator* generator) { return generator->getIsActive(); }
            );
        }
};

