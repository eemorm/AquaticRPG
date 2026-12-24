#pragma once

#include <string>
#include <utility>

#include "HealthComponent.hpp"
#include "StatsComponent.hpp"

class Enemy
{
    private:
        std::string name;
        std::string texture;
        HealthComponent health{1};
        StatsComponent stats{};

    public:
        Enemy(std::string name, int maxHealth, int attack, int defense, std::string texture = {})
        {
            this->name = std::move(name);
            this->texture = std::move(texture);
            health = HealthComponent(maxHealth);
            stats.attack = attack;
            stats.defense = defense;
        }

        std::string getName() { return name; }
        std::string getTexture() { return texture; }
        HealthComponent& getHealthComponent() { return health; }
        int getAttack() { return stats.attack; }
        int getDefense() { return stats.defense; }
};
