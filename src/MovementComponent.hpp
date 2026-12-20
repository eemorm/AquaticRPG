#pragma once

#include <cmath>
#include <functional>
#include <SFML/Graphics.hpp>
#include "InputManager.hpp"
#include "HitboxComponent.hpp"

class MovementComponent
{
    private:
        float speed = 100.f;
    public:
        MovementComponent() {}

        void update(sf::Vector2f& pos, float dt, HitboxComponent& hitbox,
                    const std::function<bool(sf::FloatRect)>& canMove)
        {
            sf::Vector2f direction(0.f, 0.f);

            if(Input::down("up"))
                direction.y--;
            if(Input::down("down"))
                direction.y++;
            if(Input::down("left"))
                direction.x--;
            if(Input::down("right"))
                direction.x++;

            if (direction.x != 0.f || direction.y != 0.f)
                direction /= std::sqrt(direction.x * direction.x + direction.y * direction.y);

            sf::Vector2f newPos = pos;
            newPos.x += direction.x * speed * dt;
            if(canMove(hitbox.getBounds(newPos)))
            {
                pos.x = newPos.x;
            }

            newPos = pos;
            newPos.y += direction.y * speed * dt;
            if(canMove(hitbox.getBounds(newPos)))
            {
                pos.y = newPos.y;
            }
        }
};
