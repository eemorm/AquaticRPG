#include <array>
#include <iostream>
#include <filesystem>
#include <fstream>
#include <memory>
#include <utility>
#include <vector>

#include "Camera.hpp"
#include "InputManager.hpp"
#include "TimeManager.hpp"
#include "AssetManager.hpp"
#include "GameMap.hpp"
#include "TileDatabase.hpp"
#include "MapRenderer.hpp"
#include "Player.hpp"
#include "Door.hpp"
#include "Generator.hpp"
#include "World.hpp"

int main() 
{
    sf::RenderWindow window(sf::VideoMode(1280, 720), "AquaticRPG");

    TileDatabase tiles;
    tiles.load("tiles.json");

    MapRenderer renderer;

    Camera camera({854,480});

    camera.getView().setCenter(
        24.f,
        56.f
    );

    camera.zoom(0.5f);

    Input::bind("up", sf::Keyboard::W);
    Input::bind("down", sf::Keyboard::S);
    Input::bind("left", sf::Keyboard::A);
    Input::bind("right", sf::Keyboard::D);
    Input::bind("interact", sf::Keyboard::E);

    Player player(Assets::getTexture("assets/textures/dude.png"));
    
    auto currentWorld = std::make_unique<World>("maps/lab1.json", &player);
    float tileSize = static_cast<float>(currentWorld->getMap().getTileSize());

    auto& generatorTexture = Assets::getTexture("assets/textures/environment/generator.png");
    float generatorSize = 2.f * tileSize;
    std::array<sf::Vector2f, 3> generatorPositions{{
        {896.f, 432.f},
        {1136.f, 928.f},
        {1840.f, 464.f}
    }};

    std::vector<Generator*> generators;
    for (auto& position : generatorPositions)
    {
        auto generator = std::make_unique<Generator>(position, generatorTexture, generatorSize);
        generators.push_back(generator.get());
        currentWorld->addModule(std::move(generator));
    }
    GeneratorGroup generatorGroup(generators);

    auto doorModule = std::make_unique<Door>(sf::Vector2f{2528.f, 832.f},
        Assets::getTexture("assets/textures/environment/door.png"), tileSize);
    Door* door = doorModule.get();
    currentWorld->addModule(std::move(doorModule));

    Assets::playMusic("assets/music/veryunfinished.mp3", true, 10.f);

    while (window.isOpen()) 
    {
        sf::Event e;
        while (window.pollEvent(e))
            if (e.type == sf::Event::Closed) window.close();

        Input::update(); 
        Time::update();

        player.update(Time::delta, [&](sf::FloatRect bounds)
        {
            return currentWorld->canMove(bounds);
        });
        if (Input::pressed("interact"))
        {
            currentWorld->interactNear(player.getHitboxCenter(), tileSize * 1.5f);
            if (generatorGroup.areAllGeneratorsOn())
                door->open();
        }

        camera.follow(player.getSprite().getPosition());
        window.clear();
        camera.apply(window);
        renderer.draw(window, currentWorld->getMap(), tiles);
        currentWorld->drawModules(window);
        player.draw(window);
        window.display();
    }
}
