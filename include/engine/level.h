# pragma once
#include <map>
#include <memory>

#include "config.h"
#include "SFML/Graphics/Rect.hpp"
#include "SFML/Graphics/Texture.hpp"

namespace engine
{
struct Tile
{
    sf::Vector2<int> arrayPos;
    sf::Vector2f worldPos; // Pixel value (levelTiles * cellPixelSize), before scale
    sf::Texture texture;
    sf::IntRect textureRect;
    bool isStatic;
};

struct Item
{
    sf::Vector2<int> arrayPos;
    sf::Vector2f worldPos; // Pixel value (levelTiles * cellPixelSize), before scale
    sf::Texture texture;
    sf::IntRect textureRect;
};

class Level
{
public:
    std::vector<Tile>& getTiles()
    {
        return _levelTiles;
    }

    std::vector<std::shared_ptr<Item>>& getItems()
    {
        return _items;
    }

    void clearTetrisRows();

    void moveDown(Tile& tile) const;

    void moveAllTilesDown()
    {
        for (auto& tile : _levelTiles)
        {
            moveDown(tile);
        }
    }

private:
    std::vector<Tile> _levelTiles;
    std::vector<std::shared_ptr<Item>> _items;
};

}
