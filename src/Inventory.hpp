#pragma once

#include <cstddef>
#include <utility>
#include <vector>

#include "Item.hpp"

class Inventory
{
    private:
        std::vector<Item> inventory;
    public:
        void add(Item item) { inventory.push_back(std::move(item)); }
        void remove(int index)
        {
            if (index >= 0 && static_cast<std::size_t>(index) < inventory.size())
                inventory.erase(inventory.begin() + index);
        }

        std::vector<Item> getItems() { return inventory; }
};
