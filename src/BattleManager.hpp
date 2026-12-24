#pragma once

#include <algorithm>
#include <cstddef>
#include <memory>
#include <string>
#include <utility>
#include <vector>

#include <SFML/System.hpp>

#include "AssetManager.hpp"
#include "BattleUI.hpp"
#include "Enemy.hpp"
#include "Inventory.hpp"
#include "ItemDB.hpp"
#include "Player.hpp"
#include "SpellDB.hpp"
#include "ui/UIManager.hpp"

class BattleManager
{
    public:
        enum class State
        {
            Closed,
            Fighting,
            Won,
            Lost
        };

    private:
        Player& player;
        Inventory& inventory;
        UIManager& ui;
        UITheme theme;
        sf::Vector2u windowSize;

        State state = State::Closed;
        Enemy enemy{"", 1, 0, 0};

        void showCommands(BattleUI& screen, std::string message = "Choose a move.")
        {
            screen.setMenu(message,
            {
                {"Attack", [this](BattleUI& view)
                {
                    int power = player.getAttack() + player.getWeaponAttackBonus();
                    hitEnemy(view, "Attack", power - enemy.getDefense());
                }},
                {"Magic", [this](BattleUI& view) { showSpells(view); }},
                {"Item", [this](BattleUI& view) { showItems(view); }}
            });
        }

        void showSpells(BattleUI& screen)
        {
            std::vector<BattleUI::Action> actions;
            for (auto spell : SpellDB::startingSpells)
            {
                actions.push_back({spell.name, [this, spell](BattleUI& view)
                {
                    int defense = spell.ignoresDefense ? 0 : enemy.getDefense();
                    hitEnemy(view, spell.name, player.getMagic() + spell.power - defense);
                }});
            }
            actions.push_back({"Back", [this](BattleUI& view) { showCommands(view); }});
            screen.setMenu("", std::move(actions));
        }

        void showItems(BattleUI& screen, std::string message = "")
        {
            auto items = inventory.getItems();
            std::size_t medKitIndex = items.size();
            int count = 0;
            for (std::size_t i = 0; i < items.size(); ++i)
            {
                if (items[i].isHealingItem() && items[i].name == ItemDB::MedKit.name)
                {
                    if (medKitIndex == items.size())
                        medKitIndex = i;
                    ++count;
                }
            }

            std::vector<BattleUI::Action> actions;
            if (count > 0)
            {
                actions.push_back({ItemDB::MedKit.name + " x" + std::to_string(count),
                    [this, medKitIndex](BattleUI& view) { useItem(view, medKitIndex); }});
            }
            actions.push_back({"Back", [this](BattleUI& view) { showCommands(view); }});
            screen.setMenu(message, std::move(actions));
        }

        void useItem(BattleUI& screen, std::size_t index)
        {
            auto& health = player.getHealthComponent();
            if (health.getHealth() == health.getMaxHealth())
            {
                showItems(screen, "Your HP is already full.");
                return;
            }

            int restored = inventory.useHealingItem(index, health);
            if (restored == 0)
                showItems(screen);
            else
                finishPlayerTurn(screen, "Used " + ItemDB::MedKit.name + ". Restored " + std::to_string(restored) + " HP.");
        }

        void hitEnemy(BattleUI& screen, std::string move, int damage)
        {
            auto& health = enemy.getHealthComponent();
            int hpBefore = health.getHealth();
            health.takeDamage(std::max(1, damage));
            finishPlayerTurn(screen, move + " dealt " + std::to_string(hpBefore - health.getHealth()) + " damage.");
        }

        void finishPlayerTurn(BattleUI& screen, std::string report)
        {
            auto& playerHealth = player.getHealthComponent();
            auto& enemyHealth = enemy.getHealthComponent();
            int damageTaken = 0;

            if (!enemyHealth.isAlive())
            {
                state = State::Won;
                report += " Victory.";
            }
            else
            {
                int hpBefore = playerHealth.getHealth();
                int defense = player.getDefense() + player.getEquippedArmor().defenseBonus;
                playerHealth.takeDamage(std::max(1, enemy.getAttack() - defense));
                damageTaken = hpBefore - playerHealth.getHealth();
                report += " You took " + std::to_string(damageTaken) + ".";

                if (!playerHealth.isAlive())
                {
                    state = State::Lost;
                    report = "Defeat. HP restored on return.";
                }
            }

            screen.updateHealth(playerHealth, enemyHealth, damageTaken > 0);
            if (state == State::Fighting)
                showCommands(screen, std::move(report));
            else
                screen.setMenu(report, {{"Return to Lab", [this](BattleUI&) { closeBattle(); }}});
        }

    public:
        BattleManager(Player& player, Inventory& inventory, UIManager& ui,
                      UITheme theme, sf::Vector2u windowSize)
            : player(player), inventory(inventory), ui(ui), theme(theme), windowSize(windowSize)
        {
        }

        void startBattle(Enemy opponent)
        {
            if (isOpen() || ui.blocksGameplayInput() || !player.getHealthComponent().isAlive())
                return;

            enemy = std::move(opponent);
            sf::Sprite enemySprite;
            auto texture = enemy.getTexture();
            if (!texture.empty())
                enemySprite.setTexture(Assets::getTexture(texture));
            auto battle = std::make_unique<BattleUI>(theme, windowSize, enemy.getName(),
                                                     player.getSprite(), enemySprite);
            battle->updateHealth(player.getHealthComponent(), enemy.getHealthComponent());
            showCommands(*battle);

            UIScreen screen;
            screen.setModal(true);
            screen.addElement(std::move(battle));
            ui.pushScreen(std::move(screen));
            state = State::Fighting;
        }

        void closeBattle()
        {
            if (!isOpen())
                return;

            if (state == State::Lost)
            {
                auto& health = player.getHealthComponent();
                health.heal(health.getMaxHealth());
            }

            ui.popScreen();
            state = State::Closed;
        }

        State getState() { return state; }
        bool isOpen() { return state != State::Closed; }
};
