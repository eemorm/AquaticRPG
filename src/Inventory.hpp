#pragma once

#include <cstddef>
#include <utility>
#include <vector>

#include "Item.hpp"

class Inventory
{
    private:
        std::vector<Item> inventory;
        std::size_t capacity;
        bool open = false;
    public:
        Inventory(std::size_t c) { capacity = c; }
        void add(Item item) { if (inventory.size() < capacity) inventory.push_back(std::move(item)); }
        void remove(int index)
        {
            if (index >= 0 && static_cast<std::size_t>(index) < inventory.size())
                inventory.erase(inventory.begin() + index);
        }

        std::vector<Item> getItems() { return inventory; }
        std::size_t getCapacity() { return capacity; }
        bool isFull() { return capacity == inventory.size(); }
        bool isOpen() { return open; }
        void changeInventoryOpenStatus() { open = !open; }
};
