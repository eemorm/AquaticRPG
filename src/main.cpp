#include "Camera.hpp"
#include "InputManager.hpp"
#include "TimeManager.hpp"
#include "AssetManager.hpp"
#include "TileDatabase.hpp"
#include "MapRenderer.hpp"
#include "Player.hpp"
#include "Lab1.hpp"
#include "World.hpp"
#include "ui/UIManager.hpp"
#include "ui/UILabel.hpp"
#include "ui/UIPanel.hpp"

int main() 
{
    sf::Vector2u windowSize{1280, 720}; 
    sf::RenderWindow window(sf::VideoMode(windowSize.x, windowSize.y), "AquaticRPG");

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

    UIManager ui;
    ui.setVirtualSize(windowSize);

    /*
    UIScreen screen;

    auto panel = std::make_unique<UIPanel>();
    panel->setPosition({0.f, 0.f});
    panel->setSize(sf::Vector2f(windowSize));
    panel->setColor(sf::Color(19, 42, 79));
    screen.addElement(std::move(panel));

    auto name = std::make_unique<UILabel>(Assets::getFont("assets/fonts/sharetech.ttf"), "Inventory");
    name->setPosition({20.f, 20.f});
    screen.addElement(std::move(name));

    ui.pushScreen(std::move(screen));
    */

    Assets::playMusic("assets/music/vocalchop.mp3", true, 10.f);

    while (window.isOpen()) 
    {
        bool blockGameplayInput = ui.blocksGameplayInput();
        sf::Event e;
        while (window.isOpen() && window.pollEvent(e))
        {
            if (e.type == sf::Event::Closed)
            {
                window.close();
                break;
            }

            ui.handleEvent(e, window);
            blockGameplayInput = blockGameplayInput || ui.blocksGameplayInput();
        }
        if (!window.isOpen())
            break;

        Input::update(); 
        Time::update();

        if (!blockGameplayInput)
            world.updatePlayer(player, Time::delta);

        camera.follow(player.getSprite().getPosition());
        window.clear();
        camera.apply(window);
        renderer.draw(window, world.getMap(), tiles);
        world.drawModules(window);
        player.draw(window);
        ui.draw(window);
        window.display();
    }
}
