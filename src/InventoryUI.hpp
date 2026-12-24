#pragma once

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

class InventoryUI : public UIContainer
{
    private:
        struct EquipmentSlot
        {
            const Item& item;
            UILabel title;
            UIPanel frame;
            UIImage icon;
            UILabel emptyText;

            EquipmentSlot(const Item& equippedItem, UITheme theme, const char* name)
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
                const float centerX = position.x + frame.getSize().x / 2.f;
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
                const bool occupied = item.type != ItemType::Normal;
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

        Player& player;
        std::vector<Item> items;
        sf::Vector2f gridPosition{56.f, 138.f};
        sf::Vector2f slotSize{100.f, 78.f};
        std::size_t gridColumns = 6;
        UILabel moneyText;
        UILabel previewName;
        UILabel previewDescription;
        UILabel previewAttribute;
        std::array<UILabel, 4> statValues;
        UIImage previewIcon;
        std::array<EquipmentSlot, 3> equipmentSlots;

        void addStatsPanel(UITheme theme)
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
                const float x = 776.f + static_cast<float>(i) * 112.f;
                auto name = std::make_unique<UILabel>(theme, names[i]);
                name->setPosition({x, 434.f});
                name->setCharacterSize(18);
                addChild(std::move(name));

                statValues[i].setPosition({x, 456.f});
                statValues[i].setCharacterSize(22);
                statValues[i].setColor(theme.accentColor);
            }
        }

        void showItem(const Item& item)
        {
            setPreviewText(item.name, item.description);
            sf::String attribute;
            if (item.type == ItemType::Armor)
                attribute = "Defense Bonus: " + std::to_string(item.defenseBonus);
            else if (item.type == ItemType::Accessory && !item.effectDescription.empty())
                attribute = "Effect: " + item.effectDescription;
            else if (item.type == ItemType::Weapon || item.attackBonus != 0)
                attribute = "Attack Bonus: " + std::to_string(item.attackBonus);

            previewAttribute.setText(attribute);
            previewAttribute.setVisible(!attribute.isEmpty());

            previewIcon.setVisible(!item.texture.empty());
            if (previewIcon.isVisible())
                previewIcon.setTexture(Assets::getTexture(item.texture));
        }

    public:
        InventoryUI(Inventory& inventory, Player& player, sf::Vector2u windowSize, UITheme theme)
            : player(player),
              items(inventory.getItems()),
              moneyText(theme, L"MONEY  \u2014"),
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

            auto group = std::make_unique<UIContainer>();
            group->setPosition(gridPosition);
            group->setLayout(UIContainer::Layout::Grid);
            group->setGridColumns(gridColumns);

            for (std::size_t i = 0; i < inventory.getCapacity(); ++i)
            {
                auto slot = std::make_unique<UIContainer>();
                slot->setSize(slotSize);

                auto border = std::make_unique<UIPanel>();
                border->setSize(slot->getSize());
                border->setColor(theme.panelColor);
                bool previewSlot = i == 0 && !items.empty();
                border->setBorder(previewSlot ? theme.accentColor : theme.borderColor,
                                  previewSlot ? 2.f * theme.borderThickness : theme.borderThickness);
                slot->addChild(std::move(border));

                if (i < items.size() && !items[i].texture.empty())
                {
                    auto icon = std::make_unique<UIImage>(Assets::getTexture(items[i].texture));
                    icon->setPosition({34.f, 23.f});
                    icon->setSize({32.f, 32.f});
                    slot->addChild(std::move(icon));
                }

                group->addChild(std::move(slot));
            }
            addChild(std::move(group));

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

            addStatsPanel(theme);

            if (!items.empty())
                showItem(items.front());
            else
            {
                auto emptyLabel = std::make_unique<UILabel>(theme, "Backpack is empty");
                emptyLabel->setPosition(gridPosition + sf::Vector2f{12.f, -36.f});
                emptyLabel->setCharacterSize(20);
                emptyLabel->setColor(theme.accentColor);
                addChild(std::move(emptyLabel));
            }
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
            updateStats(player.getAttack(), player.getDefense(), player.getMagic(), player.getSpeed());

            bool leftClick = event.type == sf::Event::MouseButtonPressed &&
                event.mouseButton.button == sf::Mouse::Left;

            if (event.type != sf::Event::MouseMoved && !leftClick)
                return UIContainer::onEvent(event, mouse, bounds);

            if (!bounds.contains(mouse))
                return false;

            const sf::Vector2f origin{bounds.left, bounds.top};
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
            moneyText.draw(target, origin);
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
