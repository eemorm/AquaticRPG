#include "Camera.hpp"
#include "Dialogue.hpp"
#include "InputManager.hpp"
#include "TimeManager.hpp"
#include "AssetManager.hpp"
#include "BattleManager.hpp"
#include "TileDatabase.hpp"
#include "MapRenderer.hpp"
#include "Player.hpp"
#include "Lab1.hpp"
#include "World.hpp"
#include "Inventory.hpp"
#include "InventoryUI.hpp"
#include "ItemDB.hpp"
#include "ui/UI.hpp"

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
    player.setStats(12, 10, 4, 6);

    UIManager ui;
    ui.setVirtualSize(windowSize);
    UITheme uiTheme{
        .font = Assets::getFont("assets/fonts/sharetech.ttf"),
        .panelColor = {25, 36, 56},
        .borderColor = {100, 140, 180},
        .backgroundColor = {19, 42, 79},
        .accentColor = {170, 207, 239}
    };

    Dialogue dialogue(ui, uiTheme, windowSize, "assets/dialogue.txt");
    Inventory inventory(36);
    BattleManager battle(player, inventory, ui, uiTheme, windowSize);
    World world("maps/lab1.json", &player);
    Lab1::addModules(world, dialogue, inventory, battle);

    inventory.add(ItemDB::LabNote);
    inventory.add(ItemDB::LabNote);
    inventory.add(ItemDB::LabNote);
    inventory.add(ItemDB::LabNote);
    inventory.add(ItemDB::LabNote);
    inventory.add(ItemDB::LabNote);
    inventory.add(ItemDB::LabNote);
    inventory.add(ItemDB::LabNote);
    inventory.add(ItemDB::LabNote);
    inventory.add(ItemDB::LabNote);
    inventory.add(ItemDB::LabNote);
    inventory.add(ItemDB::LabNote);
    inventory.add(ItemDB::ShockBaton);

    Assets::playMusic("assets/music/vocalchop.mp3", true, 10.f);

    Time::clock.restart();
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
            if (dialogue.handleEvent(e))
                continue;
            if (!battle.isOpen() && e.type == sf::Event::KeyReleased && e.key.code == sf::Keyboard::I)
            {
                if (inventory.isOpen())
                {
                    ui.popScreen();
                }
                else
                {
                    UIScreen screen;
                    screen.setModal(true);
                    screen.addElement(std::make_unique<InventoryUI>(inventory, player, windowSize, uiTheme));
                    ui.pushScreen(std::move(screen));
                }
                inventory.changeInventoryOpenStatus();
            }

            ui.handleEvent(e, window);
            blockGameplayInput = blockGameplayInput || ui.blocksGameplayInput();
        }
        if (!window.isOpen())
            break;

        Input::update(); 
        Time::update();

        dialogue.update(Time::delta);

        if (!blockGameplayInput)
            world.updatePlayer(player, Time::delta);

        window.clear();
        if (!battle.isOpen())
        {
            camera.follow(player.getSprite().getPosition());
            camera.apply(window);
            renderer.draw(window, world.getMap(), tiles);
            world.drawModules(window);
            player.draw(window);
        }
        ui.draw(window);
        window.display();
    }
}
