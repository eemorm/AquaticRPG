#pragma once

#include <initializer_list>
#include <optional>
#include <string_view>

#include "Item.hpp"

namespace ItemDB
{
    inline ItemData LabNote
    {
        .id = "lab_note",
        .name = "Lab Note",
        .description = "A note recovered from the lab.",
        .iconPath = "assets/textures/environment/paper.png"
    };
}
