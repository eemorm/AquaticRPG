#pragma once

#include <SFML/Graphics.hpp>

class UIElement
{
    private:
        sf::Vector2f position{0.f, 0.f};
        sf::Vector2f size{0.f, 0.f};
        bool visible = true;
        bool enabled = true;

    public:
        virtual ~UIElement() = default;

        sf::Vector2f getPosition() { return position; }
        void setPosition(sf::Vector2f newPosition) { position = newPosition; }

        sf::Vector2f getSize() { return size; }
        void setSize(sf::Vector2f newSize) { size = newSize; }

        sf::FloatRect getBounds(sf::Vector2f parentOrigin = {})
        {
            return {parentOrigin + position, size};
        }

        bool isVisible() { return visible; }
        void setVisible(bool newVisibility) { visible = newVisibility; }

        bool isEnabled() { return enabled; }
        void setEnabled(bool newEnabled) { enabled = newEnabled; }

        void draw(sf::RenderTarget& target, sf::Vector2f parentOrigin = {})
        {
            if (visible)
                onDraw(target, getBounds(parentOrigin));
        }

        bool handleEvent(sf::Event& event, sf::Vector2f pointerPosition, sf::Vector2f parentOrigin = {})
        {
            return visible && enabled && onEvent(event, pointerPosition, getBounds(parentOrigin));
        }

    protected:
        virtual void onDraw(sf::RenderTarget& target, sf::FloatRect bounds) = 0;
        // Return true after changing the screen or its elements to stop routing this event.
        virtual bool onEvent(sf::Event&, sf::Vector2f, sf::FloatRect) { return false; }
};
