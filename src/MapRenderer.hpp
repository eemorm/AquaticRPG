#pragma once

#include <algorithm>
#include <SFML/Graphics.hpp>

#include "GameMap.hpp"
#include "TileDatabase.hpp"

class MapRenderer
{
    public:
        void draw(
            sf::RenderWindow& window,
            const GameMap& map,
            TileDatabase& tiles
        )
        {
            drawLayer(
                window,
                map,
                tiles,
                GameMap::Layer::Ground
            );

            drawLayer(
                window,
                map,
                tiles,
                GameMap::Layer::Objects
            );

        }
    private:
        void drawLayer(
            sf::RenderWindow& window,
            const GameMap& map,
            TileDatabase& tiles,
            GameMap::Layer layer
        )
        {
            sf::Sprite sprite;

            for(int y = 0;
                y < map.getHeight();
                y++)
            {
                for(int x = 0;
                    x < map.getWidth();
                    x++)
                {
                    int id =
                        map.getTile(
                            x,
                            y,
                            layer
                        );

                    if(id == 0)
                        continue;

                    sprite.setTexture(
                        tiles.getTexture(id), true
                    );

                    float size =
                        static_cast<float>(
                            map.getTileSize()
                        );


                    const auto bounds = sprite.getLocalBounds();
                    const float scale = size / std::max(bounds.width, bounds.height);
                    sprite.setOrigin(bounds.width / 2.f, bounds.height / 2.f);
                    sprite.setScale(scale, scale);


                    sprite.setPosition(
                        x * size + size / 2.f,
                        y * size + size / 2.f
                    );


                    sprite.setRotation(
                        map.getRotation(
                            x,
                            y,
                            layer
                        )
                    );
                    window.draw(sprite);
                }
            }
        }
};
