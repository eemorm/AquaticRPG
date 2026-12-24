#pragma once

#include <array>
#include <string>

struct Spell
{
    std::string name;
    int power;
    bool ignoresDefense;
};

namespace SpellDB
{
    inline std::array startingSpells{
        Spell{"Spark", 4, true},
        Spell{"Frost Shard", 10, false}
    };
}
