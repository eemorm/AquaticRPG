#include "Camera.hpp"
#include "InputManager.hpp"
#include "TimeManager.hpp"
#include "AssetManager.hpp"
#include "TileDatabase.hpp"
#include "MapRenderer.hpp"
#include "Player.hpp"
#include "Lab1.hpp"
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
    
    World world("maps/lab1.json", &player);
    Lab1::addModules(world);

    Assets::playMusic("assets/music/veryunfinished.mp3", true, 10.f);

    while (window.isOpen()) 
    {
        sf::Event e;
        while (window.pollEvent(e))
            if (e.type == sf::Event::Closed) window.close();

        Input::update(); 
        Time::update();

        world.updatePlayer(player, Time::delta);

        camera.follow(player.getSprite().getPosition());
        window.clear();
        camera.apply(window);
        renderer.draw(window, world.getMap(), tiles);
        world.drawModules(window);
        player.draw(window);
        window.display();
    }
}
