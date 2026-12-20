#pragma once

#include <algorithm>
#include <cmath>

#include "UIPanel.hpp"

class UIProgressBar : public UIElement
{
    private:
        UIPanel background;
        UIPanel fill;
        float progress = 0.f;

    public:
        UIProgressBar()
        {
            setBackgroundColor(sf::Color::Black);
            setFillColor(sf::Color::Green);
        }

        explicit UIProgressBar(UITheme theme)
        {
            setBackgroundColor(theme.panelColor);
            setFillColor(theme.progressColor);
        }

        void setBackgroundColor(sf::Color color) { background.setColor(color); }
        void setFillColor(sf::Color color) { fill.setColor(color); }

        float getProgress() { return progress; }
        void setProgress(float fraction)
        {
            progress = std::isnan(fraction) ? 0.f : std::clamp(fraction, 0.f, 1.f);
        }

    protected:
        void onDraw(sf::RenderTarget& target, sf::FloatRect bounds) override
        {
            sf::Vector2f origin{bounds.left, bounds.top};
            background.setSize({bounds.width, bounds.height});
            background.draw(target, origin);

            fill.setSize({bounds.width * progress, bounds.height});
            fill.draw(target, origin);
        }
};
