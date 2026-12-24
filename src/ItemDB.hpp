#pragma once

#include "Item.hpp"

namespace ItemDB
{
    inline Item LabNote
    {
        .name = "Lab Note",
        .description = "A note recovered from the lab.",
        .texture = "assets/textures/environment/paper.png"
    };
    inline Item ShockBaton
    {
        .name = "Shock Baton",
        .description = "A security baton recovered from the lab.",
        .texture = "assets/textures/environment/generator.png",
        .type = ItemType::Weapon,
        .attackBonus = 4
    };

    inline const Item SalvageWrench
    {
        .name = "Salvage Wrench",
        .description = "A heavy wrench from the lab's tool kit.",
        .texture = "assets/textures/items/salvage_wrench.png",
        .type = ItemType::Weapon,
        .attackBonus = 2
    };

    inline const Item DiveSuit
    {
        .name = "Dive Suit",
        .description = "A basic suit for working underwater.",
        .texture = "assets/textures/items/dive_suit.png",
        .type = ItemType::Armor,
        .defenseBonus = 2
    };

    inline const Item ReinforcedDiveSuit
    {
        .name = "Reinforced Dive Suit",
        .description = "A dive suit with reinforced plating.",
        .texture = "assets/textures/items/reinforced_dive_suit.png",
        .type = ItemType::Armor,
        .defenseBonus = 4
    };

    inline const Item PressureCharm
    {
        .name = "Pressure Charm",
        .description = "A bright charm shaped like a pressure gauge.",
        .texture = "assets/textures/items/pressure_charm.png",
        .type = ItemType::Accessory,
        .effectDescription = "Resists stun"
    };
}
