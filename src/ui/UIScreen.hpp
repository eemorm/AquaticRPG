#pragma once

#include <memory>
#include <utility>
#include <vector>

#include "UIElement.hpp"

class UIScreen
{
    private:
        std::vector<std::unique_ptr<UIElement>> elements;
        bool modal = false;

    public:
        UIScreen() = default;
        UIScreen(UIScreen&&) = default;
        UIScreen& operator=(UIScreen&&) = default;

        void addElement(std::unique_ptr<UIElement> element)
        {
            if (element)
                elements.push_back(std::move(element));
        }

        bool isEmpty() { return elements.empty(); }
        bool isModal() { return modal; }
        void setModal(bool enabled) { modal = enabled; }

        bool handleEvent(sf::Event& event, sf::Vector2f pointerPosition)
        {
            for (auto element = elements.rbegin(); element != elements.rend(); ++element)
            {
                if ((*element)->handleEvent(event, pointerPosition))
                    return true;
            }

            return false;
        }

        void draw(sf::RenderTarget& target)
        {
            for (auto& element : elements)
                element->draw(target);
        }
};
