#pragma once
#include <stdexcept>
#include <valarray>

#include "level.h"
#include "timer.h"

namespace engine
{

enum class TetrominoType { I, O, T, S, Z, J, L };

class Tetromino {
public:
    Tetromino(const std::vector<Tile>& tiles, const sf::Vector2<int> center)
        : _tiles(tiles), _center(center), _statisTimer(Timer(tetrominoStasisDelay))
    {
        _statisTimer.reset(tetrominoStasisDelay);
    }
    
    void rotate(const std::vector<Tile>& levelTiles, const bool clockwise)
    {
        _statisTimer.reset(tetrominoStasisDelay);
        std::vector<sf::Vector2<int>> originalPositions;
        
        originalPositions.reserve(_tiles.size());
        for (auto& tile : _tiles)
        {
            originalPositions.push_back(tile.arrayPos);
        }
    
        // Rotate each tile
        for (auto& tile : _tiles)
        {
            rotateTile(tile.arrayPos, _center, clockwise);
        }
    
        // Wall kick
        if (!isValidPosition(_tiles, levelTiles))
        {
            // Try to wall kick to the right
            for (auto& tile : _tiles)
            {
                tile.arrayPos.x += 1;
            }
            if (isValidPosition(_tiles, levelTiles))
            {
                return;
            }
    
            // Try to wall kick to the left
            for (auto& tile : _tiles)
            {
                tile.arrayPos.x -= 2;
            }
            if (isValidPosition(_tiles, levelTiles))
            {
                return;
            }
    
            // Try to wall kick to the right
            for (auto& tile : _tiles)
            {
                tile.arrayPos.x += 1;
                tile.arrayPos.y += 1;
            }
            if (isValidPosition(_tiles, levelTiles))
            {
                return;
            }
    
            // Try to wall kick to the left
            for (auto& tile : _tiles)
            {
                tile.arrayPos.x -= 2;
            }
            if (isValidPosition(_tiles, levelTiles))
            {
                return;
            }
    
            // Try to wall kick to the right
            for (auto& tile : _tiles)
            {
                tile.arrayPos.x += 1;
            }
            if (isValidPosition(_tiles, levelTiles))
            {
                return;
            }
    
            // Restore original positions
            for (size_t i = 0; i < _tiles.size(); ++i)
            {
                _tiles[i].arrayPos = originalPositions[i];
            }
        }
    }

    // Set the position of the entire tetromino to a specific grid position
    void setPosition(const sf::Vector2<int>& newPos)
    {
        // Calculate offset based on current position of the first tile
        sf::Vector2<int> offset = newPos - _tiles[0].arrayPos;

        // Move each tile by the offset
        for (Tile& tile : _tiles) {
            tile.arrayPos += offset;
            tile.worldPos = { static_cast<float>(tile.arrayPos.x * cellPixelSize),
                              static_cast<float>(tile.arrayPos.y * cellPixelSize) };
        }

        // Move the rotation center by the same offset
        _center += offset;
    }

    sf::Vector2<int> getCenter() const
    {
        return _center;
    }
    
    void move(const sf::Vector2<int> direction, const std::vector<Tile>& levelTiles)
    {
        // Check for collision with other tiles
        for (const Tile& tile : _tiles)
        {
            if (!isValidPosition(tile.arrayPos + direction, levelTiles))
            {
                return; // Collision detected
            }
        }

        for (Tile& tile : _tiles)
        {
            tile.arrayPos += direction;
            tile.worldPos = { static_cast<float>(tile.arrayPos.x * cellPixelSize), static_cast<float>(tile.arrayPos.y * cellPixelSize + uiPixelHeight) };
        }

        _center += direction;

        if(direction.y > 0) // Down
        {
            _statisTimer.reset(tetrominoStasisDelay);
        }
    }

    bool isBelowBottom() const
    {
       int amountBelowBottom = 0;

       for (const auto& tile : _tiles)
       {
           if(tile.arrayPos.y > levelTilesY-1)
           {
               amountBelowBottom++;
           }
       }

        return amountBelowBottom >= _tiles.size();
    }

    std::vector<Tile> getTiles() const
    {
        return _tiles;
    }

    void updateStasisTimer(float deltaTime)
    {
        _statisTimer.update(deltaTime);
    }

    bool isStatisTimerElapsed() const
    {
        return _statisTimer.hasElapsed();
    }
    

private:
    std::vector<Tile> _tiles;
    sf::Vector2<int> _center;

    Timer _statisTimer;

    void rotateTile(sf::Vector2<int>& tilePos, sf::Vector2<int> center, bool clockwise) {
        int relativeX = tilePos.x - center.x;
        int relativeY = tilePos.y - center.y;

        if (clockwise) {
            // 90-degree rotation
            tilePos.x = center.x + relativeY;
            tilePos.y = center.y - relativeX;
        } else {
            // 270-degree rotation
            tilePos.x = center.x - relativeY;
            tilePos.y = center.y + relativeX;
        }
    }

    bool isValidPosition(const sf::Vector2<int>& arrayPos, const std::vector<Tile>& levelTiles) {
        // Check if the tile is within the bounds of the grid
        // if (arrayPos.x < 0 || arrayPos.x >= levelTilesX || arrayPos.y < 0 || arrayPos.y >= levelTilesY) {
        //     return false; // Out of bounds
        // }

        if (arrayPos.x < 0 || arrayPos.x >= levelTilesX || arrayPos.y < 0) {
            return false; // Out of bounds
        }

        // Check if the position collides with another tile
        for (const Tile& levelTile : levelTiles) {
            if (arrayPos == levelTile.arrayPos) {
                return false; // Collision with another tile
            }
        }
        return true;
    }

    bool isValidPosition(const std::vector<Tile>& tiles, const std::vector<Tile>& levelTiles) {
        for (const Tile& tile : tiles) {
            if (!isValidPosition(tile.arrayPos, levelTiles)) {
                return false;
            }
        }
        return true;
    }

};

class TetrominoFactory {
public:
    TetrominoFactory(const sf::Texture& tetrominoTexture) : _tetrominoTexture(tetrominoTexture) {}

    Tetromino createTetromino(TetrominoType type) {
        switch (type) {
            case TetrominoType::I:
                return createI();
            case TetrominoType::O:
                return createO();
            case TetrominoType::T:
                return createT();
            case TetrominoType::S:
                return createS();
            case TetrominoType::Z:
                return createZ();
            case TetrominoType::J:
                return createJ();
            case TetrominoType::L:
                return createL();
        }
        throw std::invalid_argument("Unknown tetromino type.");
    }

private:
    sf::Texture _tetrominoTexture; // Texture for all tetromino tiles

    // Create the individual tetromino functions with texture setup
    Tetromino createI() {
        std::vector<Tile> tiles = {
            createTile({3, 0}, sf::IntRect(0, 0, cellPixelSize, cellPixelSize)),
            createTile({4, 0}, sf::IntRect(0, 0, cellPixelSize, cellPixelSize)),
            createTile({5, 0}, sf::IntRect(0, 0, cellPixelSize, cellPixelSize)),
            createTile({6, 0}, sf::IntRect(0, 0, cellPixelSize, cellPixelSize))
        };
        sf::Vector2<int> center = {4, 0}; // Rotation center
        return Tetromino(tiles, center);
    }

    Tetromino createO() {
        std::vector<Tile> tiles = {
            createTile({4, 0}, sf::IntRect(24, 0, cellPixelSize, cellPixelSize)),
            createTile({5, 0}, sf::IntRect(24, 0, cellPixelSize, cellPixelSize)),
            createTile({4, 1}, sf::IntRect(24, 0, cellPixelSize, cellPixelSize)),
            createTile({5, 1}, sf::IntRect(24, 0, cellPixelSize, cellPixelSize))
        };
        sf::Vector2<int> center = {4, 0}; // Unused for O-tetromino
        return Tetromino(tiles, center);
    }

    Tetromino createT() {
        std::vector<Tile> tiles = {
            createTile({3, 1}, sf::IntRect(8, 8, cellPixelSize, cellPixelSize)),
            createTile({4, 1}, sf::IntRect(8, 8, cellPixelSize, cellPixelSize)),
            createTile({5, 1}, sf::IntRect(8, 8, cellPixelSize, cellPixelSize)),
            createTile({4, 0}, sf::IntRect(8, 8, cellPixelSize, cellPixelSize))
        };
        sf::Vector2<int> center = {4, 1}; // Rotation center
        return Tetromino(tiles, center);
    }

    Tetromino createS() {
        std::vector<Tile> tiles = {
            createTile({3, 1}, sf::IntRect(0, 8, cellPixelSize, cellPixelSize)),
            createTile({4, 1}, sf::IntRect(0, 8, cellPixelSize, cellPixelSize)),
            createTile({4, 0}, sf::IntRect(0, 8, cellPixelSize, cellPixelSize)),
            createTile({5, 0}, sf::IntRect(0, 8, cellPixelSize, cellPixelSize))
        };
        sf::Vector2<int> center = {4, 1}; // Rotation center
        return Tetromino(tiles, center);
    }

    Tetromino createZ() {
        std::vector<Tile> tiles = {
            createTile({3, 0}, sf::IntRect(16, 8, cellPixelSize, cellPixelSize)),
            createTile({4, 0}, sf::IntRect(16, 8, cellPixelSize, cellPixelSize)),
            createTile({4, 1}, sf::IntRect(16, 8, cellPixelSize, cellPixelSize)),
            createTile({5, 1}, sf::IntRect(16, 8, cellPixelSize, cellPixelSize))
        };
        sf::Vector2<int> center = {4, 1}; // Rotation center
        return Tetromino(tiles, center);
    }

    Tetromino createJ() {
        std::vector<Tile> tiles = {
            createTile({3, 0}, sf::IntRect(16, 0, cellPixelSize, cellPixelSize)),
            createTile({3, 1}, sf::IntRect(16, 0, cellPixelSize, cellPixelSize)),
            createTile({4, 1}, sf::IntRect(16, 0, cellPixelSize, cellPixelSize)),
            createTile({5, 1}, sf::IntRect(16, 0, cellPixelSize, cellPixelSize))
        };
        sf::Vector2<int> center = {4, 1}; // Rotation center
        return Tetromino(tiles, center);
    }

    Tetromino createL() {
        std::vector<Tile> tiles = {
            createTile({5, 0}, sf::IntRect(8, 0, cellPixelSize, cellPixelSize)),
            createTile({3, 1}, sf::IntRect(8, 0, cellPixelSize, cellPixelSize)),
            createTile({4, 1}, sf::IntRect(8, 0, cellPixelSize, cellPixelSize)),
            createTile({5, 1}, sf::IntRect(8, 0, cellPixelSize, cellPixelSize))
        };
        sf::Vector2<int> center = {4, 1}; // Rotation center
        return Tetromino(tiles, center);
    }

    // Helper function to create a Tile with grid position and texture rect
    Tile createTile(const sf::Vector2<int>& arrayPos, const sf::IntRect& textureRect) {
        Tile tile;
        tile.isStatic = false;
        tile.arrayPos = arrayPos;
        tile.worldPos = { static_cast<float>(arrayPos.x * cellPixelSize), static_cast<float>(arrayPos.y * cellPixelSize + uiPixelHeight) };
        tile.texture = _tetrominoTexture;
        tile.textureRect = textureRect; // Assign texture rect for this tile
        return tile;
    }
};


}

