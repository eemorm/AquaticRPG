#pragma once

#include <algorithm>
#include <memory>
#include <utility>

#include <SFML/System.hpp>

#include "AssetManager.hpp"
#include "BattleUI.hpp"
#include "Enemy.hpp"
#include "Player.hpp"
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
        UIManager& ui;
        UITheme theme;
        sf::Vector2u windowSize;

        State state = State::Closed;
        Enemy enemy{"", 1, 0, 0};

        void resolveRound()
        {
            auto& playerHealth = player.getHealthComponent();
            if (!playerHealth.isAlive())
            {
                state = State::Lost;
                return;
            }

            auto& enemyHealth = enemy.getHealthComponent();
            int playerAttackPower = player.getAttack() + player.getWeaponAttackBonus();
            int damageToEnemy = std::max(1, playerAttackPower - enemy.getDefense());
            enemyHealth.takeDamage(damageToEnemy);

            if (!enemyHealth.isAlive())
            {
                state = State::Won;
                return;
            }

            int playerDefense = player.getDefense() + player.getEquippedArmor().defenseBonus;
            int damageToPlayer = std::max(1, enemy.getAttack() - playerDefense);
            playerHealth.takeDamage(damageToPlayer);

            if (!playerHealth.isAlive())
                state = State::Lost;
        }

        void handleAction(BattleUI& screen)
        {
            if (state != State::Fighting)
            {
                closeBattle();
                return;
            }

            resolveRound();
            screen.updateHealth(player.getHealthComponent(), enemy.getHealthComponent());
            if (state == State::Won)
                screen.showResult("Victory");
            else if (state == State::Lost)
                screen.showResult("Defeat. HP restored on return.");
        }

    public:
        BattleManager(Player& player, UIManager& ui, UITheme theme, sf::Vector2u windowSize)
            : player(player), ui(ui), theme(theme), windowSize(windowSize)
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
                                                     player.getSprite(), enemySprite,
                                                     [this](BattleUI& screen) { handleAction(screen); });
            battle->updateHealth(player.getHealthComponent(), enemy.getHealthComponent());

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
