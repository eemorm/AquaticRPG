#include "MovementComponent.hpp"

#include <cmath>

#include "HitboxComponent.hpp"
#include "InputManager.hpp"
#include "World.hpp"

void MovementComponent::update(sf::Vector2f& pos, float dt, HitboxComponent& hitbox, World& world)
{
    sf::Vector2f direction(0.f, 0.f);

    if (Input::down("up"))
        direction.y--;
    if (Input::down("down"))
        direction.y++;
    if (Input::down("left"))
        direction.x--;
    if (Input::down("right"))
        direction.x++;

    if (direction.x != 0.f || direction.y != 0.f)
        direction /= std::sqrt(direction.x * direction.x + direction.y * direction.y);

    sf::Vector2f newPos = pos;
    newPos.x += direction.x * speed * dt;
    if (world.canMove(hitbox.getBounds(newPos)))
        pos.x = newPos.x;

    newPos = pos;
    newPos.y += direction.y * speed * dt;
    if (world.canMove(hitbox.getBounds(newPos)))
        pos.y = newPos.y;
}
