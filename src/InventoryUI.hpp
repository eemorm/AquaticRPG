#pragma once

#include <algorithm>
#include <array>
#include <cstddef>
#include <memory>
#include <string>
#include <utility>
#include <vector>

#include "AssetManager.hpp"
#include "Inventory.hpp"
#include "Player.hpp"
#include "ui/UIContainer.hpp"
#include "ui/UIImage.hpp"
#include "ui/UILabel.hpp"
#include "ui/UIPanel.hpp"
#include "ui/UIProgressBar.hpp"

class InventoryUI : public UIContainer
{
    private:
        struct BackpackSlot
        {
            UIPanel frame;
            UIImage icon;
        };

        struct EquipmentSlot
        {
            Item& item;
            UILabel title;
            UIPanel frame;
            UIImage icon;
            UILabel emptyText;

            EquipmentSlot(Item& equippedItem, UITheme theme, sf::String name)
                : item(equippedItem), title(theme, name), frame(theme), emptyText(theme, "Empty")
            {
                title.setCharacterSize(18);
                frame.setColor(theme.backgroundColor);
                constexpr float frameSize = 96.f;
                frame.setSize({frameSize, frameSize});
                icon.setSize({48.f, 48.f});
                emptyText.setCharacterSize(16);
                emptyText.setColor(theme.accentColor);
            }

            void setPosition(sf::Vector2f position)
            {
                frame.setPosition(position);
                float centerX = position.x + frame.getSize().x / 2.f;
                auto titleBounds = title.getTextBounds();
                title.setPosition({centerX - titleBounds.left - titleBounds.width / 2.f,
                                   position.y - 30.f});
                icon.setPosition({centerX - icon.getSize().x / 2.f,
                                  position.y + (frame.getSize().y - icon.getSize().y) / 2.f});
                auto emptyBounds = emptyText.getTextBounds();
                emptyText.setPosition({centerX - emptyBounds.left - emptyBounds.width / 2.f,
                                       position.y + (frame.getSize().y - emptyBounds.height) / 2.f -
                                           emptyBounds.top});
            }

            void updateIcon()
            {
                bool occupied = item.type != ItemType::Normal;
                emptyText.setVisible(!occupied);
                icon.setVisible(occupied && !item.texture.empty());
                if (icon.isVisible())
                    icon.setTexture(Assets::getTexture(item.texture));
            }

            void draw(sf::RenderTarget& target, sf::Vector2f origin)
            {
                title.draw(target, origin);
                frame.draw(target, origin);
                icon.draw(target, origin);
                emptyText.draw(target, origin);
            }
        };

        Inventory& inventory;
        Player& player;
        UITheme theme;
        std::vector<Item> items;
        std::vector<BackpackSlot> backpackSlots;
        sf::Vector2f gridPosition{56.f, 138.f};
        sf::Vector2f slotSize{100.f, 78.f};
        std::size_t gridColumns = 6;
        UILabel moneyText;
        UILabel healthText;
        UIProgressBar healthBar;
        UILabel itemStatus;
        UILabel emptyBackpack;
        UILabel previewName;
        UILabel previewDescription;
        UILabel previewAttribute;
        std::array<UILabel, 4> statValues;
        UIImage previewIcon;
        std::array<EquipmentSlot, 3> equipmentSlots;

        void updateHealth()
        {
            auto& health = player.getHealthComponent();
            int current = health.getHealth();
            int maximum = health.getMaxHealth();
            healthText.setText("Health: " + std::to_string(current) + "/" + std::to_string(maximum));
            healthBar.setProgress(static_cast<float>(current) / maximum);
        }

        void updateBackpack()
        {
            for (std::size_t i = 0; i < backpackSlots.size(); ++i)
            {
                auto& icon = backpackSlots[i].icon;
                bool hasTexture = i < items.size() && !items[i].texture.empty();
                icon.setVisible(hasTexture);
                if (hasTexture)
                    icon.setTexture(Assets::getTexture(items[i].texture));
            }

            emptyBackpack.setVisible(items.empty());
            if (!backpackSlots.empty())
            {
                backpackSlots.front().frame.setBorder(items.empty() ? theme.borderColor : theme.accentColor,
                                                       items.empty() ? theme.borderThickness : 2.f * theme.borderThickness);
            }
        }

        void useConsumable(std::size_t index)
        {
            auto& health = player.getHealthComponent();
            int restored = inventory.useHealingItem(index, health);
            if (restored == 0)
            {
                itemStatus.setText(health.getHealth() == health.getMaxHealth()
                    ? "Health is already full." : "Item unavailable.");
                return;
            }

            itemStatus.setText("Restored " + std::to_string(restored) + " HP.");
            items = inventory.getItems();
            updateBackpack();
            updateHealth();
            if (!items.empty())
                showItem(items[std::min(index, items.size() - 1)]);
            else
            {
                setPreviewText("", "");
                previewIcon.setVisible(false);
            }
        }

        void addStatsPanel()
        {
            auto panel = std::make_unique<UIPanel>();
            panel->setPosition({760.f, 397.f});
            panel->setSize({460.f, 100.f});
            panel->setColor(theme.backgroundColor);
            addChild(std::move(panel));

            auto heading = std::make_unique<UILabel>(theme, "STATS");
            heading->setPosition({776.f, 404.f});
            heading->setCharacterSize(20);
            addChild(std::move(heading));

            constexpr std::array names{"Attack", "Defense", "Magic", "Speed"};
            for (std::size_t i = 0; i < names.size(); ++i)
            {
                float x = 776.f + static_cast<float>(i) * 112.f;
                auto name = std::make_unique<UILabel>(theme, names[i]);
                name->setPosition({x, 434.f});
                name->setCharacterSize(18);
                addChild(std::move(name));

                statValues[i].setPosition({x, 456.f});
                statValues[i].setCharacterSize(22);
                statValues[i].setColor(theme.accentColor);
            }
        }

        void showItem(Item& item)
        {
            setPreviewText(item.name, item.description);
            sf::String attribute;
            if (item.type == ItemType::Armor)
                attribute = "Defense Bonus: " + std::to_string(item.defenseBonus);
            else if (item.type == ItemType::Accessory && !item.effectDescription.empty())
                attribute = "Effect: " + item.effectDescription;
            else if (item.type == ItemType::Weapon || item.attackBonus != 0)
                attribute = "Attack Bonus: " + std::to_string(item.attackBonus);
            else if (item.isHealingItem())
                attribute = "Click to use";

            previewAttribute.setText(attribute);
            previewAttribute.setVisible(!attribute.isEmpty());

            previewIcon.setVisible(!item.texture.empty());
            if (previewIcon.isVisible())
                previewIcon.setTexture(Assets::getTexture(item.texture));
        }

    public:
        InventoryUI(Inventory& inventory, Player& player, sf::Vector2u windowSize, UITheme theme)
            : inventory(inventory),
              player(player),
              theme(theme),
              items(inventory.getItems()),
              backpackSlots(inventory.getCapacity()),
              moneyText(theme, L"MONEY  \u2014"),
              healthText(theme, ""),
              healthBar(theme),
              itemStatus(theme, ""),
              emptyBackpack(theme, "Backpack is empty"),
              previewName(theme, ""),
              previewDescription(theme, ""),
              previewAttribute(theme, ""),
              statValues{{
                  {theme, L"\u2014"}, {theme, L"\u2014"},
                  {theme, L"\u2014"}, {theme, L"\u2014"}
              }},
              equipmentSlots{{
                  {player.getEquippedWeapon(), theme, "Weapon"},
                  {player.getEquippedArmor(), theme, "Armor"},
                  {player.getEquippedAccessory(), theme, "Accessory"}
              }}
        {
            setSize(sf::Vector2f(windowSize));

            auto background = std::make_unique<UIPanel>();
            background->setSize(getSize());
            background->setColor(theme.backgroundColor);
            addChild(std::move(background));

            auto backpackPanel = std::make_unique<UIPanel>();
            backpackPanel->setPosition({24.f, 88.f});
            backpackPanel->setSize({680.f, 568.f});
            backpackPanel->setColor(theme.panelColor);
            addChild(std::move(backpackPanel));

            auto detailsPanel = std::make_unique<UIPanel>();
            detailsPanel->setPosition({724.f, 88.f});
            detailsPanel->setSize({532.f, 568.f});
            detailsPanel->setColor(theme.panelColor);
            addChild(std::move(detailsPanel));

            auto title = std::make_unique<UILabel>(theme, "INVENTORY");
            title->setPosition({32.f, 32.f});
            title->setCharacterSize(28);
            addChild(std::move(title));

            healthText.setPosition({200.f, 36.f});
            healthText.setCharacterSize(22);
            healthText.setColor(theme.accentColor);
            healthBar.setPosition({368.f, 44.f});
            healthBar.setSize({144.f, 8.f});
            healthBar.setFillColor(theme.accentColor);
            itemStatus.setPosition({536.f, 38.f});
            itemStatus.setCharacterSize(18);
            itemStatus.setColor(theme.accentColor);
            updateHealth();

            moneyText.setPosition({1104.f, 36.f});
            moneyText.setCharacterSize(22);
            moneyText.setColor(theme.accentColor);

            auto detailsTitle = std::make_unique<UILabel>(theme, "ITEM DETAILS");
            detailsTitle->setPosition({760.f, 100.f});
            detailsTitle->setCharacterSize(22);
            addChild(std::move(detailsTitle));

            sf::Vector2f equipmentPosition{782.f, 545.f};
            for (auto& slot : equipmentSlots)
            {
                slot.setPosition(equipmentPosition);
                slot.updateIcon();
                equipmentPosition.x += 160.f;
            }

            emptyBackpack.setPosition(gridPosition + sf::Vector2f{12.f, -36.f});
            emptyBackpack.setCharacterSize(20);
            emptyBackpack.setColor(theme.accentColor);
            for (std::size_t i = 0; i < backpackSlots.size(); ++i)
            {
                auto& slot = backpackSlots[i];
                auto position = gridPosition + sf::Vector2f{
                    static_cast<float>(i % gridColumns) * slotSize.x,
                    static_cast<float>(i / gridColumns) * slotSize.y
                };
                slot.frame.setPosition(position);
                slot.frame.setSize(slotSize);
                slot.frame.setColor(theme.panelColor);
                slot.frame.setBorder(theme.borderColor, theme.borderThickness);
                slot.icon.setPosition(position + sf::Vector2f{34.f, 23.f});
                slot.icon.setSize({32.f, 32.f});
            }
            updateBackpack();

            auto previewPanel = std::make_unique<UIPanel>(theme);
            previewPanel->setPosition({760.f, 138.f});
            previewPanel->setSize({156.f, 156.f});
            addChild(std::move(previewPanel));

            previewIcon.setPosition({790.f, 168.f});
            previewIcon.setSize({96.f, 96.f});
            previewIcon.setVisible(false);
            previewName.setPosition({948.f, 155.f});
            previewName.setCharacterSize(28);

            previewAttribute.setPosition({948.f, 200.f});
            previewAttribute.setCharacterSize(20);
            previewAttribute.setColor(theme.accentColor);
            previewAttribute.setVisible(false);

            auto descriptionTitle = std::make_unique<UILabel>(theme, "Description");
            descriptionTitle->setPosition({760.f, 306.f});
            descriptionTitle->setCharacterSize(22);
            addChild(std::move(descriptionTitle));

            previewDescription.setPosition({760.f, 337.f});
            previewDescription.setCharacterSize(20);
            previewDescription.setColor(theme.accentColor);

            addStatsPanel();
            updateStats(player.getAttack(), player.getDefense(), player.getMagic(), player.getSpeed());

            if (!items.empty())
                showItem(items.front());
        }

        void setMoneyText(sf::String text) { moneyText.setText(text); }
        sf::String getMoneyText() { return moneyText.getText(); }

        void updateStats(int attack, int defense, int magic, int speed)
        {
            statValues[0].setText(std::to_string(attack));
            statValues[1].setText(std::to_string(defense));
            statValues[2].setText(std::to_string(magic));
            statValues[3].setText(std::to_string(speed));
        }

        void setPreviewText(sf::String name, sf::String description)
        {
            previewName.setText(name);
            previewDescription.setText(description);
            previewAttribute.setVisible(false);
        }

        sf::String getPreviewName() { return previewName.getText(); }
        sf::String getPreviewDescription() { return previewDescription.getText(); }

    protected:
        bool onEvent(sf::Event& event, sf::Vector2f mouse, sf::FloatRect bounds) override
        {
            bool leftClick = event.type == sf::Event::MouseButtonPressed &&
                event.mouseButton.button == sf::Mouse::Left;

            if (event.type != sf::Event::MouseMoved && !leftClick)
                return UIContainer::onEvent(event, mouse, bounds);

            if (!bounds.contains(mouse))
                return false;

            sf::Vector2f origin{bounds.left, bounds.top};
            if (event.type == sf::Event::MouseMoved)
            {
                for (auto& slot : equipmentSlots)
                {
                    if (!slot.frame.getBounds(origin).contains(mouse))
                        continue;

                    if (slot.item.type != ItemType::Normal)
                        showItem(slot.item);
                    return true;
                }
            }

            auto localMouse = mouse - origin - gridPosition;
            if (localMouse.x < 0.f || localMouse.y < 0.f)
                return false;

            auto column = static_cast<std::size_t>(localMouse.x / slotSize.x);
            auto row = static_cast<std::size_t>(localMouse.y / slotSize.y);
            auto index = row * gridColumns + column;
            if (column >= gridColumns || index >= items.size())
                return false;

            showItem(items[index]);

            if (leftClick)
            {
                if (items[index].type == ItemType::Consumable)
                {
                    useConsumable(index);
                    return true;
                }

                itemStatus.setText("");
                player.equipItem(items[index]);
                for (auto& slot : equipmentSlots)
                    slot.updateIcon();
            }

            return true;
        }

        void onDraw(sf::RenderTarget& target, sf::FloatRect bounds) override
        {
            UIContainer::onDraw(target, bounds);
            sf::Vector2f origin{bounds.left, bounds.top};
            for (auto& slot : backpackSlots)
            {
                slot.frame.draw(target, origin);
                slot.icon.draw(target, origin);
            }
            moneyText.draw(target, origin);
            healthText.draw(target, origin);
            healthBar.draw(target, origin);
            itemStatus.draw(target, origin);
            emptyBackpack.draw(target, origin);
            previewIcon.draw(target, origin);
            previewName.draw(target, origin);
            previewDescription.draw(target, origin);
            previewAttribute.draw(target, origin);
            for (auto& value : statValues)
                value.draw(target, origin);
            for (auto& slot : equipmentSlots)
                slot.draw(target, origin);
        }
};
