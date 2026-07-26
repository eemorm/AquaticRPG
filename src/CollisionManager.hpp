#pragma once

#include <SFML/Graphics.hpp>
#include "GameMap.hpp"

namespace Collision
{
    inline GameMap* map;

    inline bool canMove(sf::FloatRect bounds)
    {
        int tileSize = map->getTileSize();

        int leftTile = bounds.left / tileSize;
        int rightTile = (bounds.left + bounds.width) / tileSize;

        int topTile = bounds.top / tileSize;
        int bottomTile = (bounds.top + bounds.height) / tileSize;

        for (int x = leftTile; x <= rightTile; x++)
        {
            for (int y = topTile; y <= bottomTile; y++)
            {
                if (map->isBlocked(x, y))
                {
                    return false;
                }
            }
        }

        return true;
    }
}