#pragma once

#include <algorithm>
#include <cstddef>
#include <memory>
#include <utility>
#include <vector>

#include "UIElement.hpp"

class UIContainer : public UIElement
{
    public:
        enum class Layout
        {
            Manual,
            Horizontal,
            Vertical,
            Grid
        };

    private:
        std::vector<std::unique_ptr<UIElement>> children;
        Layout layout = Layout::Manual;
        sf::Vector2f spacing{0.f, 0.f};
        std::size_t gridColumns = 1;

        void layoutGrid()
        {
            sf::Vector2f cellSize{0.f, 0.f};
            for (auto& child : children)
            {
                if (!child->isVisible())
                    continue;

                auto size = child->getSize();
                cellSize.x = std::max(cellSize.x, size.x);
                cellSize.y = std::max(cellSize.y, size.y);
            }

            std::size_t index = 0;
            for (auto& child : children)
            {
                if (!child->isVisible())
                    continue;

                auto column = index % gridColumns;
                auto row = index / gridColumns;
                child->setPosition({
                    static_cast<float>(column) * (cellSize.x + spacing.x),
                    static_cast<float>(row) * (cellSize.y + spacing.y)
                });
                ++index;
            }
        }

        void layoutChildren()
        {
            if (layout == Layout::Manual)
                return;

            if (layout == Layout::Grid)
            {
                layoutGrid();
                return;
            }

            sf::Vector2f position{0.f, 0.f};
            for (auto& child : children)
            {
                if (!child->isVisible())
                    continue;

                child->setPosition(position);
                auto size = child->getSize();
                if (layout == Layout::Horizontal)
                    position.x += size.x + spacing.x;
                else
                    position.y += size.y + spacing.y;
            }
        }

    public:
        void setLayout(Layout newLayout) { layout = newLayout; }
        void setSpacing(sf::Vector2f newSpacing) { spacing = newSpacing; }
        void setGridColumns(std::size_t columns) { gridColumns = std::max<std::size_t>(1, columns); }

        void addChild(std::unique_ptr<UIElement> child)
        {
            if (child)
                children.push_back(std::move(child));
        }

    protected:
        void onDraw(sf::RenderTarget& target, sf::FloatRect bounds) override
        {
            layoutChildren();
            sf::Vector2f origin{bounds.left, bounds.top};
            for (auto& child : children)
                child->draw(target, origin);
        }

        bool onEvent(sf::Event& event, sf::Vector2f pointerPosition, sf::FloatRect bounds) override
        {
            layoutChildren();
            sf::Vector2f origin{bounds.left, bounds.top};
            for (auto child = children.rbegin(); child != children.rend(); ++child)
            {
                if ((*child)->handleEvent(event, pointerPosition, origin))
                    return true;
            }

            return false;
        }
};
