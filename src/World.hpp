#pragma once

#include <algorithm>
#include <filesystem>
#include <memory>
#include <vector>

#include "GameMap.hpp"
#include "CollisionManager.hpp"
#include "InputManager.hpp"
#include "Player.hpp"
#include "WorldModule.hpp"

class World 
{
    private:
        GameMap map;
        std::vector<std::unique_ptr<WorldModule>> modules;
    public:
        World(const std::string mapPath, Player* player)
        {
            map.load(mapPath);

            sf::Vector2f spawnPosition{100.f, 100.f};

            std::filesystem::path spawnPath(mapPath);
            spawnPath.replace_extension(".spawn.json");
            std::ifstream spawnFile(spawnPath);
            if(spawnFile)
            {
                try
                {
                    json spawnData;
                    spawnFile >> spawnData;
                    const int tileX = spawnData.at("tileX").get<int>();
                    const int tileY = spawnData.at("tileY").get<int>();
                    spawnPosition = {
                        tileX * static_cast<float>(map.getTileSize()),
                        tileY * static_cast<float>(map.getTileSize())
                    };
                }
                catch(const std::exception& error)
                {
                    std::cerr << "Could not load spawn marker: " << error.what() << "\n";
                }
            }

            player->setPosition(spawnPosition);
        }
        GameMap& getMap() { return map; }
        void addModule(std::unique_ptr<WorldModule> module) { modules.push_back(std::move(module)); }
        void updatePlayer(Player& player, float dt)
        {
            player.update(dt, *this);
            if (Input::pressed("interact"))
                interactNear(player.getHitboxCenter(), map.getTileSize() * 1.5f);
        }
        bool canMove(sf::FloatRect bounds)
        {
            if (!Collision::canMove(map, bounds))
                return false;

            for (auto& module : modules)
            {
                if (module->hasCollision() && module->getCollisionBounds().intersects(bounds))
                    return false;
            }
            return true;
        }
        void interactNear(sf::Vector2f position, float reach)
        {
            WorldModule* nearest = nullptr;
            float nearestDistanceSquared = reach * reach;

            for (auto& module : modules)
            {
                if (!module->canInteract())
                    continue;

                auto target = module->getPosition();
                if (module->hasCollision())
                {
                    auto bounds = module->getCollisionBounds();
                    target.x = std::clamp(position.x, bounds.left, bounds.left + bounds.width);
                    target.y = std::clamp(position.y, bounds.top, bounds.top + bounds.height);
                }
                auto offset = target - position;
                float distanceSquared = offset.x * offset.x + offset.y * offset.y;

                if (distanceSquared <= nearestDistanceSquared)
                {
                    nearest = module.get();
                    nearestDistanceSquared = distanceSquared;
                }
            }
            if (nearest)
                nearest->interact();
        }
        void drawModules(sf::RenderTarget& target)
        {
            for (auto& module : modules)
                module->draw(target);
        }
};
