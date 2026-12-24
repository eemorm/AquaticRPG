#pragma once

#include <string>

enum class ItemType
{
    Normal,
    Weapon,
    Armor,
    Accessory,
    Consumable
};

struct Item
{
    std::string name;
    std::string description;
    std::string texture;

    ItemType type = ItemType::Normal;
    int attackBonus = 0;
    int defenseBonus = 0;
    std::string effectDescription{};
    int healAmount = 0;

    bool isHealingItem() { return type == ItemType::Consumable && healAmount > 0; }
};
