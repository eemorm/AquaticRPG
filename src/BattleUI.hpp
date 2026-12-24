#pragma once

#include <algorithm>
#include <functional>
#include <string>
#include <utility>

#include "HealthComponent.hpp"
#include "ui/UIButton.hpp"
#include "ui/UILabel.hpp"
#include "ui/UIPanel.hpp"
#include "ui/UIProgressBar.hpp"

class BattleUI : public UIElement
{
    private:
        UIPanel background;
        sf::Sprite playerSprite;
        sf::Sprite enemySprite;
        UIPanel commands;
        std::string enemyName;
        UILabel playerHP;
        UILabel enemyHP;
        UILabel message;
        UIProgressBar playerBar;
        UIProgressBar enemyBar;
        UIButton action;
        sf::Clock hitClock;
        int playerHPShown = -1;
        int enemyHPShown = -1;
        bool playerHit = false;
        bool enemyHit = false;

        static void placeFighter(sf::Sprite& sprite, sf::Vector2f feet, float size)
        {
            auto bounds = sprite.getLocalBounds();
            float largestSide = std::max(bounds.width, bounds.height);
            if (largestSide <= 0.f)
                return;

            sprite.setOrigin(bounds.width / 2.f, bounds.height);
            sprite.setScale(size / largestSide, size / largestSide);
            sprite.setPosition(feet);
        }

        static void showHealth(UILabel& label, UIProgressBar& bar, HealthComponent& health,
                               std::string name)
        {
            int current = health.getHealth();
            int maximum = health.getMaxHealth();
            label.setText(name + "   " + std::to_string(current) + " / " +
                          std::to_string(maximum) + " HP");
            bar.setProgress(static_cast<float>(current) / maximum);
        }

        static void drawFighter(sf::RenderTarget& target, sf::Sprite sprite, sf::RenderStates states,
                                int hp, float hit)
        {
            if (hp == 0)
                sprite.setColor({165, 175, 188, 105});
            states.transform.translate(hit * 13.f, 0.f);
            target.draw(sprite, states);
        }

    public:
        BattleUI(UITheme theme, sf::Vector2u windowSize, std::string enemyName,
                 sf::Sprite playerArt, sf::Sprite enemyArt, std::function<void(BattleUI&)> onAction)
            : playerSprite(playerArt), enemySprite(enemyArt), commands(theme),
              enemyName(std::move(enemyName)), playerHP(theme, ""), enemyHP(theme, ""),
              message(theme, "Choose a move."), playerBar(theme), enemyBar(theme),
              action(theme, "Attack")
        {
            setSize(sf::Vector2f(windowSize));
            sf::Vector2f size = getSize();
            background.setSize(size);
            background.setColor(sf::Color::Black);
            placeFighter(playerSprite, {size.x * 0.29f, size.y * 0.67f}, size.y * 0.32f);
            placeFighter(enemySprite, {size.x * 0.73f, size.y * 0.64f}, size.y * 0.27f);

            constexpr float margin = 24.f;
            constexpr float padding = 16.f;
            constexpr float boxHeight = 148.f;
            float boxTop = size.y - margin - boxHeight;
            float left = margin + padding;
            float right = size.x / 2.f + padding;
            float columnWidth = size.x - left - right;
            commands.setPosition({margin, boxTop});
            commands.setSize({size.x - 2.f * margin, boxHeight});

            playerHP.setPosition({left, boxTop + padding});
            enemyHP.setPosition({right, boxTop + padding});
            playerBar.setPosition({left, boxTop + 46.f});
            enemyBar.setPosition({right, boxTop + 46.f});
            playerBar.setSize({columnWidth, 6.f});
            enemyBar.setSize({columnWidth, 6.f});
            playerBar.setBackgroundColor(theme.backgroundColor);
            enemyBar.setBackgroundColor(theme.backgroundColor);
            playerBar.setFillColor(theme.accentColor);
            enemyBar.setFillColor(theme.accentColor);

            message.setPosition({left, boxTop + 98.f});
            message.setColor(theme.accentColor);
            action.setSize({192.f, 44.f});
            action.setPosition({size.x - left - action.getSize().x, boxTop + 88.f});
            action.setOnClick([this, onAction = std::move(onAction)] { onAction(*this); });
        }

        void updateHealth(HealthComponent& player, HealthComponent& enemy)
        {
            int taken = std::max(0, playerHPShown - player.getHealth());
            int dealt = std::max(0, enemyHPShown - enemy.getHealth());
            playerHit = taken > 0;
            enemyHit = dealt > 0;
            playerHPShown = player.getHealth();
            enemyHPShown = enemy.getHealth();
            if (playerHit || enemyHit)
            {
                hitClock.restart();
                std::string text = "You dealt " + std::to_string(dealt) + " damage.";
                if (playerHit)
                    text += "  You took " + std::to_string(taken) + ".";
                message.setText(text);
            }

            showHealth(playerHP, playerBar, player, "You");
            showHealth(enemyHP, enemyBar, enemy, enemyName);
        }

        void showResult(sf::String text)
        {
            message.setText(text);
            action.setText("Return to Lab");
        }

    protected:
        bool onEvent(sf::Event& event, sf::Vector2f mouse, sf::FloatRect bounds) override
        {
            return action.handleEvent(event, mouse, {bounds.left, bounds.top});
        }

        void onDraw(sf::RenderTarget& target, sf::FloatRect bounds) override
        {
            sf::Vector2f origin{bounds.left, bounds.top};
            sf::RenderStates spriteStates;
            spriteStates.transform.translate(origin);
            background.draw(target, origin);

            float hit = std::max(0.f, 1.f - hitClock.getElapsedTime().asSeconds() / 0.20f);
            drawFighter(target, playerSprite, spriteStates, playerHPShown, playerHit ? hit : 0.f);
            drawFighter(target, enemySprite, spriteStates, enemyHPShown, enemyHit ? hit : 0.f);
            commands.draw(target, origin);
            playerHP.draw(target, origin);
            enemyHP.draw(target, origin);
            playerBar.draw(target, origin);
            enemyBar.draw(target, origin);
            message.draw(target, origin);
            action.draw(target, origin);
        }
};
