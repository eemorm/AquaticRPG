#pragma once

#include <optional>
#include <SFML/Graphics.hpp>

#include "Map.hpp"
#include "TilePalette.hpp"
#include "Tileset.hpp"



class Editor
{
private:

    Map map;

    Tileset tileset;

    TilePalette palette;

    bool erasing = false;

    bool spawnSet = false;
    int spawnTileX = 0;
    int spawnTileY = 0;


    std::string mapPath;



    sf::RenderWindow& window;


    sf::View camera;

    sf::View uiView;

    sf::Font uiFont;
    sf::Text layerText;


    Map::Layer currentLayer =
        Map::Layer::Ground;

    

    int selectedTile = 1;
    int selectedRotation = 0;



    bool gridEnabled = true;

    bool painting = false;

    bool draggingCamera = false;

    sf::Vector2i lastMousePosition;

    float zoomLevel = 1.f;



    void paintTile(
        int x,
        int y
    );


    void eraseTile(
        int x,
        int y
    );

    std::optional<sf::Vector2i> getHoveredTile() const;
    void drawLayerText(const std::optional<sf::Vector2i>& hoveredTile);

    void drawLayer(
        Map::Layer layer
    );


    void drawGrid();


    void drawPalette();

    void drawSpawnMarker();



public:


    Editor(
        sf::RenderWindow& window,
        int width,
        int height,
        const std::string& path
    );



    void handleEvent(
        sf::Event& event
    );


    void update();


    void draw();


    void save();

};
