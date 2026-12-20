#pragma once

#include <algorithm>
#include <memory>
#include <utility>
#include <vector>

#include "UIScreen.hpp"

class UIManager
{
    private:
        UIScreen baseScreen;
        std::vector<UIScreen> overlays;
        sf::Vector2u virtualSize{0, 0};

        UIScreen& getActiveScreen()
        {
            return overlays.empty() ? baseScreen : overlays.back();
        }

        sf::View makeView(sf::Vector2u targetSize)
        {
            sf::Vector2f target(targetSize);
            sf::Vector2f canvas = virtualSize.x > 0 && virtualSize.y > 0
                ? sf::Vector2f(virtualSize) : target;
            float scale = std::min(target.x / canvas.x, target.y / canvas.y);
            sf::Vector2f viewport{canvas.x * scale / target.x, canvas.y * scale / target.y};

            sf::View view(sf::FloatRect({0.f, 0.f}, canvas));
            view.setViewport({(1.f - viewport.x) / 2.f, (1.f - viewport.y) / 2.f,
                viewport.x, viewport.y});
            return view;
        }

    public:
        // A zero dimension uses the target size as the UI resolution.
        void setVirtualSize(sf::Vector2u size) { virtualSize = size; }

        void setScreen(UIScreen nextScreen) { getActiveScreen() = std::move(nextScreen); }

        void pushScreen(UIScreen screen) { overlays.push_back(std::move(screen)); }

        bool popScreen()
        {
            if (overlays.empty())
                return false;

            overlays.pop_back();
            return true;
        }

        void addElement(std::unique_ptr<UIElement> element)
        {
            getActiveScreen().addElement(std::move(element));
        }

        bool blocksGameplayInput()
        {
            for (auto& screen : overlays)
            {
                if (screen.isModal())
                    return true;
            }

            return baseScreen.isModal();
        }

        bool handleEvent(sf::Event& event, sf::RenderTarget& target)
        {
            sf::Vector2i pixel;
            switch (event.type)
            {
                case sf::Event::MouseButtonPressed:
                case sf::Event::MouseButtonReleased:
                    pixel = {event.mouseButton.x, event.mouseButton.y};
                    break;
                case sf::Event::MouseMoved:
                    pixel = {event.mouseMove.x, event.mouseMove.y};
                    break;
                case sf::Event::MouseWheelScrolled:
                    pixel = {event.mouseWheelScroll.x, event.mouseWheelScroll.y};
                    break;
                default:
                    return getActiveScreen().handleEvent(event, {});
            }

            auto size = target.getSize();
            if (size.x == 0 || size.y == 0)
                return false;

            auto view = makeView(size);
            if (!target.getViewport(view).contains(pixel))
                return false;

            return getActiveScreen().handleEvent(event, target.mapPixelToCoords(pixel, view));
        }

        void draw(sf::RenderTarget& target)
        {
            if (baseScreen.isEmpty() && overlays.empty())
                return;

            sf::Vector2u size = target.getSize();
            if (size.x == 0 || size.y == 0)
                return;

            sf::View previousView = target.getView();
            target.setView(makeView(size));

            baseScreen.draw(target);
            for (auto& screen : overlays)
                screen.draw(target);

            target.setView(previousView);
        }
};
