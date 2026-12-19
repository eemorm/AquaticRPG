#pragma once

#include <vector>
#include <algorithm>
#include <SFML/Graphics.hpp>

class Generator
{
    private:
        bool isActive = false;
        sf::Vector2f position;
        sf::Sprite sprite;
    public:
        Generator(sf::Vector2f p, sf::Texture& t) { position = p; sprite.setTexture(t);}
        bool getIsActive() const { return isActive; }
        void turnOn() { isActive = true; }
};

class GeneratorGroup
{
    private:
        std::vector<Generator> generators;
    public:
        GeneratorGroup(std::vector<Generator> g) { generators = g; }
        bool areAllGeneratorsOn()
        {
            return !generators.empty() && std::all_of(
                generators.begin(),
                generators.end(),
                [](Generator& generator) { return generator.getIsActive(); }
            );
        }
};

