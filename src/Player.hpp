#pragma once

#include <SFML/Graphics.hpp>
#include "MovementComponent.hpp"
#include "HitboxComponent.hpp"

class Player
{
    private:
        sf::Sprite sprite;
        sf::Vector2f position;

        MovementComponent movement;
        HitboxComponent hitbox{{9,8}, {4,24}};
    public:
        Player(sf::Texture& texture) : sprite(texture) {}

        void update(float dt, World& world)
        {
            movement.update(position, dt, hitbox, world);
            sprite.setPosition(position);
        }
        void draw(sf::RenderWindow& window)
        {
            window.draw(sprite);
        }

        sf::Sprite& getSprite() { return sprite; }
        sf::Vector2f getHitboxCenter()
        {
            const auto bounds = hitbox.getBounds(position);
            return {bounds.left + bounds.width / 2.f, bounds.top + bounds.height / 2.f};
        }
        void setPosition(sf::Vector2f pos) { position = pos; sprite.setPosition(position); }
};
