#include <SFML/Graphics.hpp>

#include "Dialogue.hpp"
#include "WorldModule.hpp"

class LabNote : public WorldModule
{
    sf::Sprite sprite;
    Dialogue& dialogue;
    int setId;

public:
    LabNote(sf::Texture& texture, sf::Vector2f position,
            Dialogue& dialogue, int setId)
        : sprite(texture), dialogue(dialogue), setId(setId)
    {
        auto bounds = sprite.getLocalBounds();
        sprite.setOrigin(bounds.width / 2.f, bounds.height / 2.f);
        sprite.setPosition(position);
    }

    sf::Vector2f getPosition() override { return sprite.getPosition(); }
    void interact() override { dialogue.runSet(setId); }
    void draw(sf::RenderTarget& target) override { target.draw(sprite); }
};