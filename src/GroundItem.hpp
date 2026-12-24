#pragma once

#include "AssetManager.hpp"
#include "Inventory.hpp"
#include "WorldModule.hpp"

class GroundItem : public WorldModule
{
    private:
        Item item;
        Inventory& inventory;
        sf::Sprite sprite;
        bool collected = false;

    public:
        GroundItem(const Item& item, Inventory& inventory, sf::Vector2f position)
            : item(item), inventory(inventory), sprite(Assets::getTexture(item.texture))
        {
            const auto bounds = sprite.getLocalBounds();
            sprite.setOrigin(bounds.width / 2.f, bounds.height / 2.f);
            sprite.setPosition(position);
        }

        sf::Vector2f getPosition() override { return sprite.getPosition(); }
        bool canInteract() override { return !collected; }

        void interact() override
        {
            if (!collected)
                collected = inventory.add(item);
        }

        void draw(sf::RenderTarget& target) override
        {
            if (!collected)
                target.draw(sprite);
        }
};
