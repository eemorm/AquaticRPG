#pragma once

#include "UIElement.hpp"
#include "UITheme.hpp"

class UILabel : public UIElement
{
    private:
        sf::Text text;

    public:
        UILabel(sf::Font& font, sf::String value) : text(value, font) {}

        UILabel(UITheme theme, sf::String value) : text(value, theme.font, theme.characterSize)
        {
            setColor(theme.textColor);
        }

        sf::String getText() { return text.getString(); }
        sf::FloatRect getTextBounds() { return text.getLocalBounds(); }
        void setText(sf::String value) { text.setString(value); }
        void setCharacterSize(unsigned int size) { text.setCharacterSize(size); }
        void setColor(sf::Color color) { text.setFillColor(color); }

    protected:
        void onDraw(sf::RenderTarget& target, sf::FloatRect bounds) override
        {
            text.setPosition(bounds.left, bounds.top);
            target.draw(text);
        }
};
