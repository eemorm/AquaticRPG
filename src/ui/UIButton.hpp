#pragma once

#include <functional>
#include <memory>
#include <utility>

#include "UILabel.hpp"
#include "UIPanel.hpp"

class UIButton : public UIElement
{
    private:
        UIPanel panel;
        UILabel label;
        std::shared_ptr<std::function<void()>> onClick;

    public:
        UIButton(sf::Font& font, sf::String text) : UIButton(UITheme{font}, text) {}

        UIButton(UITheme theme, sf::String text) : panel(theme), label(theme, text)
        {
            panel.setColor(theme.buttonColor);
        }

        void setText(sf::String text) { label.setText(text); }
        void setCharacterSize(unsigned int size) { label.setCharacterSize(size); }
        void setTextColor(sf::Color color) { label.setColor(color); }
        void setColor(sf::Color color) { panel.setColor(color); }
        void setBorder(sf::Color color, float thickness) { panel.setBorder(color, thickness); }
        void setOnClick(std::function<void()> callback)
        {
            onClick = callback ? std::make_shared<std::function<void()>>(std::move(callback)) : nullptr;
        }

        bool activate()
        {
            if (!isVisible() || !isEnabled() || !onClick)
                return false;

            // The callback may close the screen that owns this button.
            auto callback = onClick;
            (*callback)();
            return true;
        }

    protected:
        bool onEvent(sf::Event& event, sf::Vector2f pointerPosition, sf::FloatRect bounds) override
        {
            if (event.type != sf::Event::MouseButtonPressed || event.mouseButton.button != sf::Mouse::Left ||
                bounds.width <= 0.f || bounds.height <= 0.f)
                return false;

            return bounds.contains(pointerPosition) && activate();
        }

        void onDraw(sf::RenderTarget& target, sf::FloatRect bounds) override
        {
            if (bounds.width <= 0.f || bounds.height <= 0.f)
                return;

            sf::Vector2f origin{bounds.left, bounds.top};
            panel.setSize({bounds.width, bounds.height});
            panel.draw(target, origin);

            auto textBounds = label.getTextBounds();
            label.setPosition({
                (bounds.width - textBounds.width) / 2.f - textBounds.left,
                (bounds.height - textBounds.height) / 2.f - textBounds.top
            });
            label.draw(target, origin);
        }
};
