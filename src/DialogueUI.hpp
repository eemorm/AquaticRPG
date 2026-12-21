#pragma once

#include <algorithm>
#include <cstddef>
#include <utility>
#include <vector>

#include "ui/UILabel.hpp"
#include "ui/UIPanel.hpp"

struct DialogueEntry
{
    sf::String speaker;
    sf::String text;
};

struct DialogueSet
{
    int id = 0;
    std::vector<DialogueEntry> entries;
};

class DialogueUI : public UIElement
{
    private:
        std::size_t maxVisibleLines = 3;
        float charactersPerSecond = 30.f;
        float margin = 24.f;
        float padding = 16.f;

        UIPanel panel;
        UILabel titleLabel;
        UILabel textLabel;
        sf::Text textMeasure;
        DialogueSet dialogueSet;
        std::vector<sf::String> wrappedLines;
        std::size_t currentEntryIndex = 0;
        std::size_t currentLine = 0;
        std::size_t firstVisibleLine = 0;
        std::size_t visibleCharacters = 0;
        float revealTimer = 0.f;
        bool pausedAfterSkip = false;

        void wrapText(sf::String fullText)
        {
            wrappedLines.clear();
            float textWidth = getSize().x - 2.f * padding;
            for (std::size_t start = 0; start < fullText.getSize();)
            {
                std::size_t end = start;
                std::size_t breakAt = sf::String::InvalidPos;
                for (; end < fullText.getSize() && fullText[end] != '\n'; ++end)
                {
                    if (end > start && (fullText[end] == ' ' || fullText[end] == '\t'))
                        breakAt = end;

                    textMeasure.setString(fullText.substring(start, end - start + 1));
                    if (textMeasure.findCharacterPos(end - start + 1).x > textWidth && end > start)
                        break;
                }

                if (end == fullText.getSize() || fullText[end] == '\n')
                {
                    wrappedLines.push_back(fullText.substring(start, end - start));
                    start = end + 1;
                    continue;
                }

                if (breakAt != sf::String::InvalidPos)
                    end = breakAt;
                wrappedLines.push_back(fullText.substring(start, end - start));
                start = end;
                while (start < fullText.getSize() && (fullText[start] == ' ' || fullText[start] == '\t'))
                    ++start;
            }

            if (wrappedLines.empty())
                wrappedLines.emplace_back();
        }

        void refreshText()
        {
            sf::String visibleText;
            for (std::size_t line = firstVisibleLine; line < currentLine; ++line)
            {
                visibleText += wrappedLines[line];
                visibleText += '\n';
            }
            visibleText += wrappedLines[currentLine].substring(0, visibleCharacters);
            textLabel.setText(visibleText);
        }

        void showEntry()
        {
            auto& entry = dialogueSet.entries[currentEntryIndex];
            titleLabel.setText(entry.speaker);
            wrapText(entry.text);
            currentLine = 0;
            firstVisibleLine = 0;
            visibleCharacters = 0;
            revealTimer = 0.f;
            pausedAfterSkip = false;
            refreshText();
        }

        bool isTextFinished()
        {
            return currentLine + 1 == wrappedLines.size() &&
                   visibleCharacters == wrappedLines[currentLine].getSize();
        }

    public:
        DialogueUI(UITheme theme, sf::Vector2u windowSize)
            : panel(theme), titleLabel(theme, ""), textLabel(theme, ""),
              textMeasure("", theme.font, theme.characterSize)
        {
            float lineHeight = theme.font.getLineSpacing(theme.characterSize);
            float titleHeight = lineHeight + 8.f;
            setPosition({margin, margin});
            setSize({std::max(0.f, static_cast<float>(windowSize.x) - 2.f * margin),
                     2.f * padding + titleHeight + maxVisibleLines * lineHeight});
            panel.setSize(getSize());
            titleLabel.setPosition({padding, padding});
            titleLabel.setColor(theme.accentColor);
            textLabel.setPosition({padding, padding + titleHeight});
        }

        void setDialogue(DialogueSet newDialogueSet)
        {
            dialogueSet = std::move(newDialogueSet);
            currentEntryIndex = 0;
            if (!isFinished())
                showEntry();
        }

        void update(float dt)
        {
            if (isFinished() || pausedAfterSkip || isTextFinished() || dt <= 0.f)
                return;

            float secondsPerCharacter = 1.f / charactersPerSecond;
            revealTimer += dt;
            if (revealTimer < secondsPerCharacter)
                return;

            while (revealTimer >= secondsPerCharacter && !isTextFinished())
            {
                revealTimer -= secondsPerCharacter;
                if (visibleCharacters == wrappedLines[currentLine].getSize())
                {
                    ++currentLine;
                    visibleCharacters = 0;
                    if (currentLine - firstVisibleLine == maxVisibleLines)
                        ++firstVisibleLine;
                }
                if (visibleCharacters < wrappedLines[currentLine].getSize())
                    ++visibleCharacters;
            }
            refreshText();
        }

        void advance()
        {
            if (isFinished())
                return;

            if (isTextFinished())
            {
                ++currentEntryIndex;
                if (!isFinished())
                    showEntry();
                return;
            }

            if (pausedAfterSkip)
            {
                pausedAfterSkip = false;
                return;
            }

            currentLine = std::min(firstVisibleLine + maxVisibleLines, wrappedLines.size()) - 1;
            visibleCharacters = wrappedLines[currentLine].getSize();
            revealTimer = 0.f;
            pausedAfterSkip = !isTextFinished();
            refreshText();
        }

        bool isFinished() { return currentEntryIndex >= dialogueSet.entries.size(); }

    protected:
        void onDraw(sf::RenderTarget& target, sf::FloatRect bounds) override
        {
            if (isFinished())
                return;

            sf::Vector2f origin{bounds.left, bounds.top};
            panel.draw(target, origin);
            titleLabel.draw(target, origin);
            textLabel.draw(target, origin);
        }
};
