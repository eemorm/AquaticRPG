#pragma once

#include <charconv>
#include <fstream>
#include <iostream>
#include <memory>
#include <string>
#include <system_error>
#include <unordered_map>
#include <utility>

#include "DialogueUI.hpp"
#include "ui/UIManager.hpp"

class Dialogue
{
    private:
        UIManager& ui;
        UITheme theme;
        sf::Vector2u windowSize;
        std::unordered_map<int, DialogueSet> sets;
        DialogueUI* activeDialogue = nullptr;

        void loadSets(std::string path)
        {
            std::ifstream file(path);
            if (!file)
            {
                std::cerr << "Could not open dialogue file " << path << '\n';
                return;
            }

            DialogueSet* currentSet = nullptr;
            std::string line;
            while (std::getline(file, line))
            {
                auto separator = line.find(':');
                if (separator == std::string::npos)
                    continue;

                std::string speaker = line.substr(0, separator);
                std::string text = line.substr(separator + 1);
                if (!text.empty() && text.back() == '\r')
                    text.pop_back();
                text.erase(0, text.find_first_not_of(" \t"));

                if (speaker.starts_with("Set ") && text.empty())
                {
                    int id;
                    auto [end, error] = std::from_chars(speaker.data() + 4, speaker.data() + speaker.size(), id);
                    currentSet = nullptr;
                    if (error == std::errc{} && end == speaker.data() + speaker.size())
                    {
                        currentSet = &sets[id];
                        currentSet->id = id;
                    }
                }
                else if (currentSet)
                {
                    currentSet->entries.push_back({
                        sf::String::fromUtf8(speaker.begin(), speaker.end()),
                        sf::String::fromUtf8(text.begin(), text.end())
                    });
                }
            }
        }

    public:
        Dialogue(UIManager& ui, UITheme theme, sf::Vector2u windowSize, std::string path)
            : ui(ui), theme(theme), windowSize(windowSize)
        {
            loadSets(std::move(path));
        }

        bool runSet(int id)
        {
            auto set = sets.find(id);
            if (set == sets.end() || set->second.entries.empty())
                return false;

            if (!activeDialogue)
            {
                auto panel = std::make_unique<DialogueUI>(theme, windowSize);
                activeDialogue = panel.get();

                UIScreen screen;
                screen.setModal(true);
                screen.addElement(std::move(panel));
                ui.pushScreen(std::move(screen));
            }

            activeDialogue->setDialogue(set->second);
            return true;
        }

        bool handleEvent(sf::Event& event)
        {
            if (!activeDialogue)
                return false;

            if ((event.type == sf::Event::KeyReleased && event.key.code == sf::Keyboard::Space) ||
                (event.type == sf::Event::MouseButtonReleased && event.mouseButton.button == sf::Mouse::Left))
            {
                activeDialogue->advance();
                if (activeDialogue->isFinished())
                {
                    ui.popScreen();
                    activeDialogue = nullptr;
                }
            }
            return true;
        }

        void update(float dt)
        {
            if (activeDialogue)
                activeDialogue->update(dt);
        }
};
