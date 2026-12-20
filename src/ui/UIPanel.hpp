#pragma once

#include <algorithm>
#include <array>
#include <cstddef>
#include <cstdint>

#include "UIElement.hpp"
#include "UITheme.hpp"

class UIPanel : public UIElement
{
    public:
        struct Insets
        {
            int left = 0;
            int top = 0;
            int right = 0;
            int bottom = 0;
        };

    private:
        sf::RectangleShape rectangle;
        float borderThickness = 0.f;
        sf::Texture* panelTexture = nullptr;
        sf::IntRect textureRegion;
        Insets insets;

        static bool canSlice(sf::Vector2u textureSize, sf::IntRect region, Insets borders)
        {
            return region.left >= 0 && region.top >= 0 && region.width > 0 && region.height > 0 &&
                static_cast<std::int64_t>(region.left) + region.width <= textureSize.x &&
                static_cast<std::int64_t>(region.top) + region.height <= textureSize.y &&
                borders.left >= 0 && borders.top >= 0 && borders.right >= 0 && borders.bottom >= 0 &&
                static_cast<std::int64_t>(borders.left) + borders.right < region.width &&
                static_cast<std::int64_t>(borders.top) + borders.bottom < region.height;
        }

        static std::array<float, 4> splitAxis(float start, float length, float first, float last)
        {
            float end = start + length;
            if (first + last >= length)
            {
                float seam = start + length * (first / (first + last));
                return {start, seam, seam, end};
            }

            return {start, start + first, end - last, end};
        }

        std::array<sf::Vertex, 36> makeSlices(sf::FloatRect bounds)
        {
            auto x = splitAxis(bounds.left, bounds.width,
                static_cast<float>(insets.left), static_cast<float>(insets.right));
            auto y = splitAxis(bounds.top, bounds.height,
                static_cast<float>(insets.top), static_cast<float>(insets.bottom));
            auto u = splitAxis(static_cast<float>(textureRegion.left), static_cast<float>(textureRegion.width),
                static_cast<float>(insets.left), static_cast<float>(insets.right));
            auto v = splitAxis(static_cast<float>(textureRegion.top), static_cast<float>(textureRegion.height),
                static_cast<float>(insets.top), static_cast<float>(insets.bottom));

            std::array<sf::Vertex, 36> vertices;
            std::size_t index = 0;
            for (std::size_t row = 0; row < 3; ++row)
            {
                for (std::size_t column = 0; column < 3; ++column)
                {
                    vertices[index++] = sf::Vertex({x[column], y[row]}, {u[column], v[row]});
                    vertices[index++] = sf::Vertex({x[column + 1], y[row]}, {u[column + 1], v[row]});
                    vertices[index++] = sf::Vertex({x[column + 1], y[row + 1]}, {u[column + 1], v[row + 1]});
                    vertices[index++] = sf::Vertex({x[column], y[row + 1]}, {u[column], v[row + 1]});
                }
            }

            return vertices;
        }

    public:
        UIPanel() = default;

        explicit UIPanel(UITheme theme)
        {
            setColor(theme.panelColor);
            setBorder(theme.borderColor, theme.borderThickness);
        }

        void setColor(sf::Color color) { rectangle.setFillColor(color); }

        void setBorder(sf::Color color, float thickness)
        {
            rectangle.setOutlineColor(color);
            borderThickness = thickness;
        }

        bool setNineSlice(sf::Texture& texture, Insets borders)
        {
            auto size = texture.getSize();
            return setNineSlice(texture, {0, 0, static_cast<int>(size.x), static_cast<int>(size.y)}, borders);
        }

        bool setNineSlice(sf::Texture& texture, sf::IntRect region, Insets borders)
        {
            if (!canSlice(texture.getSize(), region, borders))
                return false;

            panelTexture = &texture;
            textureRegion = region;
            insets = borders;
            return true;
        }

        void clearNineSlice() { panelTexture = nullptr; }

    protected:
        void onDraw(sf::RenderTarget& target, sf::FloatRect bounds) override
        {
            if (bounds.width <= 0.f || bounds.height <= 0.f)
                return;

            if (panelTexture)
            {
                auto vertices = makeSlices(bounds);
                sf::RenderStates states(panelTexture);
                target.draw(vertices.data(), vertices.size(), sf::Quads, states);
                return;
            }

            rectangle.setPosition(bounds.left, bounds.top);
            rectangle.setSize({bounds.width, bounds.height});

            float maxThickness = std::min(bounds.width, bounds.height) / 2.f;
            // SFML uses a negative outline thickness for an inset border.
            rectangle.setOutlineThickness(-std::clamp(borderThickness, 0.f, maxThickness));
            target.draw(rectangle);
        }
};
