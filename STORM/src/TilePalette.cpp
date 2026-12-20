#include "TilePalette.hpp"

#include <iostream>
#include <algorithm>
#include <random>



void TilePalette::load(
    Tileset& tileset
)
{

    this->tileset = &tileset;


    tileIDs.clear();


    tileIDs =
    tileset.getIDs();



    if(!tileIDs.empty())
        selected = tileIDs[0];

    randomSelection.clear();
    if(!tileIDs.empty())
        randomSelection.push_back(selected);


    std::cout
        << "Palette loaded "
        << tileIDs.size()
        << " tiles\n";
}






void TilePalette::draw(
    sf::RenderWindow& window
)
{

    int x = 10;
    int y = 10;



    for(int id : tileIDs)
    {

        const sf::Texture* texture =
            tileset->getTexture(id);



        if(texture == nullptr)
            continue;



        sf::Sprite sprite;


        sprite.setTexture(
            *texture
        );



        const auto bounds = sprite.getLocalBounds();
        const float scale = 32.f / std::max(bounds.width, bounds.height);
        sprite.setOrigin(bounds.width / 2.f, bounds.height / 2.f);
        sprite.setPosition(x + 16.f, y + 16.f);
        sprite.setScale(scale, scale);



        window.draw(sprite);



        const bool inRandomSelection =
            std::find(randomSelection.begin(), randomSelection.end(), id) != randomSelection.end();

        if(id == selected || inRandomSelection)
        {

            sf::RectangleShape outline;


            outline.setSize(
                sf::Vector2f(
                    32.f,
                    32.f
                )
            );


            outline.setPosition(
                static_cast<float>(x),
                static_cast<float>(y)
            );


            outline.setFillColor(
                sf::Color::Transparent
            );


            outline.setOutlineThickness(
                2.f
            );


            outline.setOutlineColor(id == selected ? sf::Color::Yellow : sf::Color::Cyan);


            window.draw(outline);
        }



        x += 40;



        if(x > 180)
        {
            x = 10;
            y += 40;
        }
    }
}








bool TilePalette::handleClick(
    sf::Vector2i mouse,
    bool addToRandomSelection
)
{

    int x = 10;
    int y = 10;



    for(int id : tileIDs)
    {

        sf::FloatRect box(
            static_cast<float>(x),
            static_cast<float>(y),
            32.f,
            32.f
        );



        if(box.contains(
            static_cast<float>(mouse.x),
            static_cast<float>(mouse.y)
        ))
        {

            selected = id;

            if(addToRandomSelection)
            {
                auto found = std::find(randomSelection.begin(), randomSelection.end(), id);
                if(found == randomSelection.end())
                    randomSelection.push_back(id);
                else if(randomSelection.size() > 1)
                    randomSelection.erase(found);
            }
            else
            {
                randomSelection = {id};
            }


            std::cout
                << "Selected tile "
                << selected
                << "\n";


            return true;
        }



        x += 40;



        if(x > 180)
        {
            x = 10;
            y += 40;
        }
    }

    return false;
}






int TilePalette::getSelected() const
{
    return selected;
}

int TilePalette::getRandomTile() const
{
    if(randomSelection.empty())
        return selected;

    static std::mt19937 generator(std::random_device{}());
    std::uniform_int_distribution<std::size_t> pick(0, randomSelection.size() - 1);
    return randomSelection[pick(generator)];
}
