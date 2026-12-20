#pragma once

#include <SFML/System/Vector2.hpp>

class HitboxComponent;
class World;

class MovementComponent
{
    private:
        float speed = 100.f;
    public:
        void update(sf::Vector2f& pos, float dt, HitboxComponent& hitbox, World& world);
};
