#pragma once

#include <memory>
#include <utility>
#include <vector>

#include "AssetManager.hpp"
#include "Door.hpp"
#include "Generator.hpp"
#include "EnemyDB.hpp"
#include "EnemyEncounter.hpp"
#include "GroundItem.hpp"
#include "ItemDB.hpp"
#include "World.hpp"
#include "Dialogue.hpp"
#include "LabNote.hpp"

namespace Lab1
{
    inline Generator* addGenerator(World& world, sf::Texture& texture,
                                   sf::Vector2f position, sf::Vector2f sizeInTiles)
    {
        float tileSize = static_cast<float>(world.getMap().getTileSize());
        auto generator = std::make_unique<Generator>(position, texture, sizeInTiles * tileSize);
        auto* placedGenerator = generator.get();
        world.addModule(std::move(generator));
        return placedGenerator;
    }

    inline void addModules(World& world, Dialogue& dialogue, Inventory& inventory, BattleManager& battle)
    {
        auto& generatorTexture = Assets::getTexture("assets/textures/environment/generator.png");

        std::vector<Generator*> generators{
            addGenerator(world, generatorTexture, {896.f, 432.f}, {2.f, 2.f}),
            addGenerator(world, generatorTexture, {1136.f, 928.f}, {2.f, 2.f}),
            addGenerator(world, generatorTexture, {1840.f, 464.f}, {2.f, 2.f})
        };

        auto& doorTexture = Assets::getTexture("assets/textures/environment/door.png");
        float tileSize = static_cast<float>(world.getMap().getTileSize());
        world.addModule(std::make_unique<Door>(sf::Vector2f{2528.f, 832.f}, doorTexture,
            sf::Vector2f{1.f, 1.f} * tileSize, std::move(generators)));

        auto& paper = Assets::getTexture("assets/textures/environment/paper.png");
        world.addModule(std::make_unique<LabNote>(paper, sf::Vector2f{304.f, 752.f}, dialogue, 2));

        world.addModule(std::make_unique<GroundItem>(ItemDB::SalvageWrench, inventory,
                                                    sf::Vector2f{264.f, 760.f}));
        world.addModule(std::make_unique<GroundItem>(ItemDB::DiveSuit, inventory,
                                                    sf::Vector2f{280.f, 728.f}));
        world.addModule(std::make_unique<GroundItem>(ItemDB::ReinforcedDiveSuit, inventory,
                                                    sf::Vector2f{328.f, 728.f}));
        world.addModule(std::make_unique<GroundItem>(ItemDB::PressureCharm, inventory,
                                                    sf::Vector2f{344.f, 760.f}));
        world.addModule(std::make_unique<GroundItem>(ItemDB::MedKit, inventory,
                                                    sf::Vector2f{304.f, 776.f}));

        world.addModule(std::make_unique<EnemyEncounter>(battle, EnemyDB::TrainingDrone,
                                                        sf::Vector2f{376.f, 760.f}));
    }
}
