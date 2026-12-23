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
}
