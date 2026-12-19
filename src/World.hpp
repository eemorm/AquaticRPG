#include "GameMap.hpp"
#include "CollisionManager.hpp"
#include "Player.hpp"

class World 
{
    private:
        GameMap map;
    public:
        World(const std::string mapPath, Player* player)
        {
            map.load(mapPath);
            Collision::map = &map;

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
};
