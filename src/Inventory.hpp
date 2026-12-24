#pragma once

#include <cstddef>
#include <utility>
#include <vector>

#include "HealthComponent.hpp"
#include "Item.hpp"

class Inventory
{
    private:
        std::vector<Item> inventory;
        std::size_t capacity;
        bool open = false;
    public:
        Inventory(std::size_t c) { capacity = c; }
        bool add(Item item)
        {
            if (isFull())
                return false;

            inventory.push_back(std::move(item));
            return true;
        }
        void remove(int index)
        {
            if (index >= 0 && static_cast<std::size_t>(index) < inventory.size())
                inventory.erase(inventory.begin() + index);
        }

        int useHealingItem(std::size_t index, HealthComponent& health)
        {
            if (index >= inventory.size() || !inventory[index].isHealingItem())
                return 0;

            int hpBefore = health.getHealth();
            health.heal(inventory[index].healAmount);
            int restored = health.getHealth() - hpBefore;
            if (restored > 0)
                inventory.erase(inventory.begin() + index);
            return restored;
        }

        std::vector<Item> getItems() { return inventory; }
        std::size_t getCapacity() { return capacity; }
        bool isFull() { return capacity == inventory.size(); }
        bool isOpen() { return open; }
        void changeInventoryOpenStatus() { open = !open; }
};
