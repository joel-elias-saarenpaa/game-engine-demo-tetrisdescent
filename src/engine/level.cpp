#include "engine/level.h"

void engine::Level::clearTetrisRows()
{
    int tetrisCount = 0;
    std::map<int, int> tetrisTileMap; // Row and count
    for (const auto& levelTile : _levelTiles)
    {
        tetrisTileMap[levelTile.arrayPos.y]++;
        // if(!levelTile.isStatic)
        // {
        //     tetrisTileMap[levelTile.arrayPos.y]++;
        // }
    }
        
    for (const auto& [y, count] : tetrisTileMap)
    {
        // If tetris
        if(count >= levelTilesX)
        {
            tetrisCount++;
            // Clear row
            for (int x = 0; x < levelTilesX; x++)
            {
                std::erase_if(_levelTiles, [x, y](const Tile& tile) {
                    return tile.arrayPos.x == x && tile.arrayPos.y == y;
                });
            }
        }
    }
}

void engine::Level::moveDown(Tile& tile) const
{
    if(tile.isStatic) return;
    
    auto tileArrayPosX = tile.arrayPos.x;
    auto tileArrayPosY = tile.arrayPos.y;

    int bottomArrayPos = levelTilesY - 1;
        
    if(tileArrayPosY >= bottomArrayPos) // If at the bottom of the screen
    {
        // Do nothing
        return;
    }

    std::vector<Tile> tilesBelow;
    tilesBelow.reserve(levelTilesY);
    for (const auto& levelTile : _levelTiles)
    {
        bool isOnSameColumn = levelTile.arrayPos.x == tileArrayPosX;
        bool isBelow = levelTile.arrayPos.y > tileArrayPosY;
        if(isOnSameColumn && isBelow)
        {
            tilesBelow.push_back(levelTile);
        }
    }

    // If there are no tiles below, move all the way down
    if(tilesBelow.empty())
    {
        tile.arrayPos.y = bottomArrayPos;
        const auto gameViewPixelHeight = levelTilesY * cellPixelSize;
        tile.worldPos.y = gameViewPixelHeight + uiPixelHeight - cellPixelSize;
    }
    else
    {
        // Order tiles below by distance (sort by their Y position)
        std::ranges::sort(tilesBelow, [&tile](const Tile& a, const Tile& b) {
            return a.arrayPos.y < b.arrayPos.y;  // Sort ascending by Y position
        });

        // Move the tile just above the closest tile below
        tile.arrayPos.y = tilesBelow.front().arrayPos.y - 1;
        tile.worldPos.y = uiPixelHeight + tile.arrayPos.y * cellPixelSize;
    }
}
