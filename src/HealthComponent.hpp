#pragma once

#include <algorithm>

class HealthComponent
{
    private:
        int maxHealth;
        int currentHealth;

    public:
        HealthComponent(int mh)
        {
            maxHealth = std::max(1, mh);
            currentHealth = maxHealth;
        }

        void takeDamage(int amount)
        {
            currentHealth -= std::clamp(amount, 0, currentHealth);
        }

        void heal(int amount)
        {
            currentHealth += std::clamp(amount, 0, maxHealth - currentHealth);
        }

        int getHealth() { return currentHealth; }
        int getMaxHealth() { return maxHealth; }
        void setMaxHealth(int health)
        {
            maxHealth = std::max(1, health);
            currentHealth = std::min(currentHealth, maxHealth);
        }
        bool isAlive() { return currentHealth > 0; }
};
