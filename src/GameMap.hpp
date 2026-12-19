#pragma once

#include <string>
#include <vector>
#include <fstream>
#include <iostream>
#include <limits>
#include <stdexcept>
#include <utility>

#include "nlohmann/json.hpp"

using json = nlohmann::json;

class GameMap
{
    public:
        enum class Layer
        {
            Ground,
            Objects,
            Collision
        };
    private:
        int width = 0;
        int height = 0;
        int tileSize = 16;

        std::vector<int> ground;
        std::vector<int> groundRotation;
        std::vector<int> objects;
        std::vector<int> objectsRotation;
        std::vector<int> collision;
    public:
        bool load(
            const std::string& path
        )
        {
            std::ifstream file(path);
            if(!file)
            {
                std::cerr << "Could not open map: " << path << "\n";
                return false;
            }

            try
            {
                json data;
                file >> data;

                if(!data.is_object() ||
                   !data.contains("width") ||
                   !data.contains("height") ||
                   !data.contains("tileSize") ||
                   !data.contains("layers") ||
                   !data["layers"].is_object())
                {
                    throw std::runtime_error("missing map dimensions, tileSize, or layers");
                }

                const int loadedWidth = data.at("width").get<int>();
                const int loadedHeight = data.at("height").get<int>();
                const int loadedTileSize = data.at("tileSize").get<int>();
                if(loadedWidth <= 0 || loadedHeight <= 0 || loadedTileSize <= 0)
                    throw std::runtime_error("width, height, and tileSize must be positive");

                const long long cellCount =
                    static_cast<long long>(loadedWidth) * loadedHeight;
                if(cellCount > std::numeric_limits<int>::max())
                    throw std::runtime_error("map dimensions are too large");
                const std::size_t expectedTiles = static_cast<std::size_t>(cellCount);

                const auto readLayer = [&](const char* name)
                {
                    if(!data["layers"].contains(name) ||
                       !data["layers"][name].is_array())
                    {
                        throw std::runtime_error(std::string("missing or invalid layer: ") + name);
                    }

                    auto values = data["layers"][name].get<std::vector<int>>();
                    if(values.size() != expectedTiles)
                    {
                        throw std::runtime_error(std::string("wrong tile count in layer: ") + name);
                    }
                    return values;
                };

                const auto readRotation = [&](const char* name)
                {
                    if(!data["layers"].contains(name))
                        return std::vector<int>(expectedTiles, 0);

                    if(!data["layers"][name].is_array())
                        throw std::runtime_error(std::string("invalid rotation layer: ") + name);

                    auto values = data["layers"][name].get<std::vector<int>>();
                    if(values.size() != expectedTiles)
                    {
                        throw std::runtime_error(std::string("wrong tile count in rotation layer: ") + name);
                    }
                    return values;
                };

                auto loadedGround = readLayer("ground");
                auto loadedObjects = readLayer("objects");
                auto loadedCollision = readLayer("collision");
                auto loadedGroundRotation = readRotation("groundRotation");
                auto loadedObjectsRotation = readRotation("objectsRotation");

                width = loadedWidth;
                height = loadedHeight;
                tileSize = loadedTileSize;
                ground = std::move(loadedGround);
                objects = std::move(loadedObjects);
                collision = std::move(loadedCollision);
                groundRotation = std::move(loadedGroundRotation);
                objectsRotation = std::move(loadedObjectsRotation);

                std::cout << "Loaded map " << width << "x" << height << "\n";
                return true;
            }
            catch(const std::exception& error)
            {
                std::cerr << "Invalid map " << path << ": " << error.what() << "\n";
                return false;
            }
        }

        int getTile(
            int x,
            int y,
            Layer layer
        ) const
        {
            if(x < 0 ||
            y < 0 ||
            x >= width ||
            y >= height)
            {
                return 0;
            }

            int index = y * width + x;

            switch(layer)
            {
                case Layer::Ground:
                    return ground[index];
                case Layer::Objects:
                    return objects[index];
                case Layer::Collision:
                    return collision[index];
            }
            return 0;
        }

        int getRotation(
            int x,
            int y,
            Layer layer
        ) const
        {
            if(x < 0 ||
            y < 0 ||
            x >= width ||
            y >= height)
            {
                return 0;
            }


            int index = y * width + x;


            switch(layer)
            {
                case Layer::Ground:
                    return groundRotation[index];

                case Layer::Objects:
                    return objectsRotation[index];

                case Layer::Collision:
                    return 0;
            }


            return 0;
        }

        bool isBlocked(
            int x,
            int y
        ) const
        {

            return getTile(
                x,
                y,
                Layer::Collision
            ) != 0;

        }

        int getWidth() const
        {
            return width;
        }

        int getHeight() const
        {
            return height;
        }

        int getTileSize() const
        {
            return tileSize;
        }
};