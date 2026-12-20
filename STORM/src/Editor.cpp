#include "Editor.hpp"

#include <algorithm>
#include <iostream>
#include <filesystem>
#include <fstream>

#include "nlohmann/json.hpp"

using json = nlohmann::json;



Editor::Editor(
    sf::RenderWindow& window,
    int width,
    int height,
    const std::string& path
)
:
map(width,height,16),
window(window),
mapPath(path)
{

    tileset.load(
        "../tiles.json"
    );

    palette.load(
        tileset
    );

    camera.setSize(
        window.getDefaultView().getSize()
    );


    camera.setCenter(
        camera.getSize().x / 2.f,
        camera.getSize().y / 2.f
    );


    uiView =
        window.getDefaultView();

    if(uiFont.loadFromFile("../assets/fonts/sharetech.ttf"))
    {
        layerText.setFont(uiFont);
    }

    layerText.setCharacterSize(20);
    layerText.setFillColor(sf::Color::White);
    layerText.setPosition(1125.f, 10.f);


    palette.load(
        tileset
    );




    if(std::filesystem::exists(mapPath))
    {
        if(map.load(mapPath))
        {
            std::cout
                << "Loaded "
                << mapPath
                << "\n";
        }
        else
        {
            std::cout
                << "Failed loading map\n";
        }
    }
    else
    {
        std::cout
            << "Map does not exist\n";
    }

    std::filesystem::path spawnPath(mapPath);
    spawnPath.replace_extension(".spawn.json");
    if(std::filesystem::exists(spawnPath))
    {
        std::ifstream spawnFile(spawnPath);
        try
        {
            json spawnData;
            spawnFile >> spawnData;
            spawnTileX = spawnData.at("tileX").get<int>();
            spawnTileY = spawnData.at("tileY").get<int>();
            spawnSet = spawnTileX >= 0 && spawnTileY >= 0 &&
                       spawnTileX < map.getWidth() &&
                       spawnTileY < map.getHeight();
        }
        catch(const std::exception& error)
        {
            std::cerr << "Could not load spawn marker: " << error.what() << "\n";
        }
    }
}







void Editor::paintTile(
    int x,
    int y
)
{
    selectedTile =
        palette.getRandomTile();


    map.setTile(
        x,
        y,
        selectedTile,
        currentLayer
    );


    if(currentLayer != Map::Layer::Collision)
    {
        map.setRotation(
            x,
            y,
            selectedRotation,
            currentLayer
        );
    }
}

void Editor::eraseTile(
    int x,
    int y
)
{
    map.setTile(
        x,
        y,
        0,
        currentLayer
    );
}








void Editor::handleEvent(
    sf::Event& event
)
{

    if(event.type == sf::Event::MouseButtonPressed)
    {

        sf::Vector2i mouse =
            sf::Mouse::getPosition(window);

        const bool addToRandomSelection =
            sf::Keyboard::isKeyPressed(sf::Keyboard::LControl) ||
            sf::Keyboard::isKeyPressed(sf::Keyboard::RControl);

        if(palette.handleClick(mouse, addToRandomSelection))
            return;

        if(event.mouseButton.button == sf::Mouse::Left &&
           (sf::Keyboard::isKeyPressed(sf::Keyboard::LShift) ||
            sf::Keyboard::isKeyPressed(sf::Keyboard::RShift)))
        {
            const sf::Vector2f world = window.mapPixelToCoords(mouse, camera);
            const int tileX = static_cast<int>(world.x / map.getTileSize());
            const int tileY = static_cast<int>(world.y / map.getTileSize());

            if(tileX >= 0 && tileY >= 0 &&
               tileX < map.getWidth() && tileY < map.getHeight())
            {
                spawnTileX = tileX;
                spawnTileY = tileY;
                spawnSet = true;
            }
            return;
        }

        if(event.mouseButton.button == sf::Mouse::Left)
        {
            painting = true;
            erasing = false;
        }


        if(event.mouseButton.button == sf::Mouse::Right)
        {
            painting = true;
            erasing = true;
        }


    }



    if(event.type == sf::Event::MouseButtonReleased)
    {
        painting = false;
    }






    if(event.type ==
       sf::Event::KeyPressed)
    {


        if(event.key.code ==
           sf::Keyboard::G)
        {
            currentLayer =
                Map::Layer::Ground;
        }


        if(event.key.code ==
           sf::Keyboard::O)
        {
            currentLayer =
                Map::Layer::Objects;
        }


        if(event.key.code ==
           sf::Keyboard::C)
        {
            currentLayer =
                Map::Layer::Collision;
        }




        if(event.key.code ==
           sf::Keyboard::Tab)
        {
            gridEnabled =
                !gridEnabled;
        }





        if(event.key.control &&
           event.key.code ==
           sf::Keyboard::S)
        {
            save();
        }


        if(event.key.code == sf::Keyboard::R)
        {
            selectedRotation += 90;

            if(selectedRotation >= 360)
                selectedRotation = 0;

            std::cout
                << "Rotation: "
                << selectedRotation
                << "\n";
        }


        if(event.key.code ==
           sf::Keyboard::Up)
            camera.move(0,-16);


        if(event.key.code ==
           sf::Keyboard::Down)
            camera.move(0,16);


        if(event.key.code ==
           sf::Keyboard::Left)
            camera.move(-16,0);


        if(event.key.code ==
           sf::Keyboard::Right)
            camera.move(16,0);

    }

    // Middle mouse camera dragging
    if(event.type == sf::Event::MouseButtonPressed)
    {
        if(event.mouseButton.button == sf::Mouse::Middle)
        {
            draggingCamera = true;

            lastMousePosition =
                sf::Mouse::getPosition(window);
        }
    }


    if(event.type == sf::Event::MouseButtonReleased)
    {
        if(event.mouseButton.button == sf::Mouse::Middle)
        {
            draggingCamera = false;
        }
    }

    if(event.type == sf::Event::MouseWheelScrolled)
    {

        if(event.mouseWheelScroll.delta > 0)
        {
            camera.zoom(0.9f);
            zoomLevel *= 0.9f;
        }


        if(event.mouseWheelScroll.delta < 0)
        {
            camera.zoom(1.1f);
            zoomLevel *= 1.1f;
        }

    }
}









void Editor::update()
{
    if(draggingCamera)
    {

        sf::Vector2i mouse =
            sf::Mouse::getPosition(window);


        sf::Vector2i delta =
            lastMousePosition - mouse;


        camera.move(
            static_cast<float>(delta.x),
            static_cast<float>(delta.y)
        );


        lastMousePosition = mouse;
    }

    if(painting)
    {

        sf::Vector2i mouse =
            sf::Mouse::getPosition(window);



        sf::Vector2f world =
            window.mapPixelToCoords(
                mouse,
                camera
            );



        int x =
            world.x / map.getTileSize();


        int y =
            world.y / map.getTileSize();



        if(erasing)
            eraseTile(x,y);
        else
            paintTile(x,y);
    }
}




std::optional<sf::Vector2i> Editor::getHoveredTile() const
{
    const sf::Vector2i mouse = sf::Mouse::getPosition(window);
    if(!window.getViewport(camera).contains(mouse))
        return std::nullopt;

    const sf::Vector2f world = window.mapPixelToCoords(mouse, camera);
    const int tileSize = map.getTileSize();
    if(world.x < 0.f || world.y < 0.f ||
       world.x / tileSize >= map.getWidth() || world.y / tileSize >= map.getHeight())
        return std::nullopt;

    return sf::Vector2i{
        static_cast<int>(world.x / tileSize),
        static_cast<int>(world.y / tileSize)
    };
}

void Editor::drawLayerText(const std::optional<sf::Vector2i>& hoveredTile)
{
    std::string name;


    switch(currentLayer)
    {
        case Map::Layer::Ground:
            name = "Ground";
            break;

        case Map::Layer::Objects:
            name = "Objects";
            break;

        case Map::Layer::Collision:
            name = "Collision";
            break;
    }


    std::string positionText = "\nTile: --\nOrigin: --";
    if(hoveredTile)
    {
        const int tileSize = map.getTileSize();
        positionText = "\nTile: " + std::to_string(hoveredTile->x) + ", " +
            std::to_string(hoveredTile->y) +
            "\nOrigin: " + std::to_string(hoveredTile->x * tileSize) + ", " +
            std::to_string(hoveredTile->y * tileSize);
    }

    layerText.setString(
        "Layer: " + name +
        "\nRotation: " +
        std::to_string(selectedRotation) +
        (spawnSet
            ? "\nSpawn: (" + std::to_string(spawnTileX) + ", " +
              std::to_string(spawnTileY) + ")"
            : "\nSpawn: unset") +
        "\nShift+click to set" + positionText
    );


    window.draw(layerText);
}




void Editor::drawLayer(
    Map::Layer layer
)
{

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



            if(layer == Map::Layer::Collision)
            {
                sf::RectangleShape collision;

                collision.setSize(
                    sf::Vector2f(
                        map.getTileSize(),
                        map.getTileSize()
                    )
                );

                collision.setPosition(
                    x * map.getTileSize(),
                    y * map.getTileSize()
                );

                collision.setFillColor(
                    sf::Color(255,0,0,100)
                );

                window.draw(collision);

                continue;
            }


            // Everything below is ONLY normal tiles

            sf::Sprite sprite;


            const sf::Texture* texture =
                tileset.getTexture(id);

            if(texture == nullptr)
                continue;


            sprite.setTexture(
                *texture
            );


            float tileSize =
                static_cast<float>(
                    map.getTileSize()
                );


            const auto bounds = sprite.getLocalBounds();
            const float scale = tileSize / std::max(bounds.width, bounds.height);
            sprite.setOrigin(bounds.width / 2.f, bounds.height / 2.f);
            sprite.setScale(scale, scale);


            sprite.setPosition(
                x * tileSize + tileSize / 2.f,
                y * tileSize + tileSize / 2.f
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









void Editor::drawGrid()
{

    sf::VertexArray lines(
        sf::Lines
    );


    float size =
        map.getTileSize();

    sf::Color gridColor(
        255,
        255,
        255,
        50
    );

    for(int x=0;
        x<=map.getWidth();
        x++)
    {

        lines.append(
            sf::Vertex(
                sf::Vector2f(
                    x*size,
                    0
                ),
                gridColor
            )
        );


        lines.append(
            sf::Vertex(
                sf::Vector2f(
                    x*size,
                    map.getHeight()*size
                ),
                gridColor
            )
        );
    }



    for(int y=0;
        y<=map.getHeight();
        y++)
    {

        lines.append(
            sf::Vertex(
                sf::Vector2f(
                    0,
                    y*size
                ),
                gridColor
            )
        );


        lines.append(
            sf::Vertex(
                sf::Vector2f(
                    map.getWidth()*size,
                    y*size
                ),
                gridColor
            )
        );
    }



    window.draw(lines);
}









void Editor::drawPalette()
{
    palette.draw(window);
}


void Editor::drawSpawnMarker()
{
    if(!spawnSet)
        return;

    const float tileSize = static_cast<float>(map.getTileSize());
    sf::RectangleShape marker({tileSize, tileSize});
    marker.setPosition(spawnTileX * tileSize, spawnTileY * tileSize);
    marker.setFillColor(sf::Color(255, 220, 0, 55));
    marker.setOutlineColor(sf::Color::Magenta);
    marker.setOutlineThickness(2.f);
    window.draw(marker);

    sf::CircleShape center(3.f);
    center.setOrigin(3.f, 3.f);
    center.setPosition(
        (spawnTileX + 0.5f) * tileSize,
        (spawnTileY + 0.5f) * tileSize
    );
    center.setFillColor(sf::Color::Magenta);
    window.draw(center);
}









void Editor::draw()
{
    const auto hoveredTile = getHoveredTile();

    window.setView(
        camera
    );


    drawLayer(
        Map::Layer::Ground
    );


    drawLayer(
        Map::Layer::Objects
    );


    drawLayer(
        Map::Layer::Collision
    );



    if(gridEnabled)
        drawGrid();

    drawSpawnMarker();

    if(hoveredTile)
    {
        const float tileSize = static_cast<float>(map.getTileSize());
        sf::RectangleShape outline({tileSize, tileSize});
        outline.setPosition(hoveredTile->x * tileSize, hoveredTile->y * tileSize);
        outline.setFillColor(sf::Color::Transparent);
        outline.setOutlineColor(sf::Color::Cyan);
        outline.setOutlineThickness(-1.f);
        window.draw(outline);
    }




    window.setView(
        uiView
    );


    drawPalette();

    drawLayerText(hoveredTile);
}









void Editor::save()
{

    if(map.save(mapPath))
    {
        std::cout
            << "Saved map\n";
    }

    if(spawnSet)
    {
        std::filesystem::path spawnPath(mapPath);
        spawnPath.replace_extension(".spawn.json");

        std::ofstream spawnFile(spawnPath);
        if(spawnFile)
        {
            spawnFile << json{
                {"tileX", spawnTileX},
                {"tileY", spawnTileY}
            }.dump(4) << '\n';
            std::cout << "Saved spawn marker to " << spawnPath << "\n";
        }
        else
        {
            std::cerr << "Could not save spawn marker to " << spawnPath << "\n";
        }
    }

}
