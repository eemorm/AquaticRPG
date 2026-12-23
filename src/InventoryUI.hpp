#pragma once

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
        Player& player;
        std::vector<Item> items;
        sf::Vector2f gridPosition{56.f, 138.f};
        sf::Vector2f slotSize{100.f, 78.f};
        std::size_t gridColumns = 6;
        UILabel moneyText;
        UILabel previewName;
        UILabel previewDescription;
        UIImage previewIcon;

        void showItem(Item& item)
        {
            setPreviewText(item.name, item.description);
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
              previewDescription(theme, "")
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

            if (!items.empty())
            {
                auto previewPanel = std::make_unique<UIPanel>(theme);
                previewPanel->setPosition({760.f, 138.f});
                previewPanel->setSize({156.f, 156.f});
                addChild(std::move(previewPanel));

                previewIcon.setPosition({790.f, 168.f});
                previewIcon.setSize({96.f, 96.f});
                previewName.setPosition({948.f, 155.f});
                previewName.setCharacterSize(28);

                auto descriptionTitle = std::make_unique<UILabel>(theme, "Description");
                descriptionTitle->setPosition({760.f, 349.f});
                descriptionTitle->setCharacterSize(22);
                addChild(std::move(descriptionTitle));

                previewDescription.setPosition({760.f, 386.f});
                previewDescription.setCharacterSize(20);
                previewDescription.setColor(theme.accentColor);

                showItem(items.front());
            }
            else
            {
                previewName.setVisible(false);
                previewDescription.setVisible(false);
                previewIcon.setVisible(false);

                auto emptyLabel = std::make_unique<UILabel>(theme, "Backpack is empty");
                emptyLabel->setPosition({760.f, 138.f});
                emptyLabel->setCharacterSize(20);
                emptyLabel->setColor(theme.accentColor);
                addChild(std::move(emptyLabel));
            }
        }

        void setMoneyText(sf::String text) { moneyText.setText(text); }
        sf::String getMoneyText() { return moneyText.getText(); }

        void setPreviewText(sf::String name, sf::String description)
        {
            if (!previewName.isVisible())
                return;

            previewName.setText(name);
            previewDescription.setText(description);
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

            auto localMouse = mouse - sf::Vector2f{bounds.left, bounds.top} - gridPosition;
            if (!bounds.contains(mouse) || localMouse.x < 0.f || localMouse.y < 0.f)
                return false;

            auto column = static_cast<std::size_t>(localMouse.x / slotSize.x);
            auto row = static_cast<std::size_t>(localMouse.y / slotSize.y);
            auto index = row * gridColumns + column;
            if (column >= gridColumns || index >= items.size())
                return false;

            showItem(items[index]);

            if (leftClick)
                player.equipWeapon(items[index]);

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
        }
};
