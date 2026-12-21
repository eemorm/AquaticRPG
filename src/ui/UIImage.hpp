#pragma once

#include "UIElement.hpp"

class UIImage : public UIElement
{
    private:
        sf::Sprite sprite;

    public:
        UIImage() = default;

        explicit UIImage(sf::Texture& texture) : sprite(texture)
        {
            auto textureBounds = sprite.getLocalBounds();
            setSize({textureBounds.width, textureBounds.height});
        }

        void setTexture(sf::Texture& texture) { sprite.setTexture(texture, true); }
        void setTextureRect(sf::IntRect rect) { sprite.setTextureRect(rect); }

    protected:
        void onDraw(sf::RenderTarget& target, sf::FloatRect bounds) override
        {
            auto textureBounds = sprite.getLocalBounds();
            if (textureBounds.width == 0.f || textureBounds.height == 0.f ||
                bounds.width <= 0.f || bounds.height <= 0.f)
                return;

            sprite.setPosition(bounds.left, bounds.top);
            sprite.setScale(bounds.width / textureBounds.width, bounds.height / textureBounds.height);
            target.draw(sprite);
        }
};
