#pragma once

#include <utility>

#include "AssetManager.hpp"
#include "BattleManager.hpp"
#include "Enemy.hpp"
#include "WorldModule.hpp"

class EnemyEncounter : public WorldModule
{
    private:
        BattleManager& battle;
        Enemy enemy;
        sf::Sprite sprite;

    public:
        EnemyEncounter(BattleManager& battle, Enemy opponent, sf::Vector2f position)
            : battle(battle), enemy(std::move(opponent))
        {
            auto texture = enemy.getTexture();
            if (!texture.empty())
                sprite.setTexture(Assets::getTexture(texture));

            auto bounds = sprite.getLocalBounds();
            sprite.setOrigin(bounds.width / 2.f, bounds.height / 2.f);
            sprite.setPosition(position);
        }

        sf::Vector2f getPosition() override { return sprite.getPosition(); }
        void interact() override { battle.startBattle(enemy); }
        void draw(sf::RenderTarget& target) override { target.draw(sprite); }
};
