#pragma once

#include <string>

enum class ItemType
{
    Normal,
    Weapon,
    Armor
};

struct Item
{
    std::string name;
    std::string description;
    std::string texture;

    ItemType type;
    int attackBonus;
    int defenseBonus;
};