#pragma once
#include <string>
#include <unordered_map>

#include "SFML/Graphics/Rect.hpp"

// Timer settings
inline float playerMoveDownDelayNormal = 0.5f;
inline float playerMoveDownDelayFast = 0.05f;
inline float playerMoveHorizontalDelay = 0.1f;
inline float playerRotateDelay = 0.1f;

inline float tetrominoStasisDelay = 2.0f;

// Level settings
constexpr int levelTilesX = 10;
constexpr int levelTilesY = 15;

// Cell settings
constexpr int cellPixelSize = 8;
constexpr int cellScale = 6;

// UI settings
constexpr int uiHeight = cellPixelSize * cellScale * 3;
constexpr int uiPixelHeight = uiHeight / cellScale;

// Window settings
const std::string windowTitle  = "Tetris Descent";
constexpr int screenPixelWidth  = cellPixelSize * cellScale * levelTilesX;
constexpr int screenPixelHeight = cellPixelSize * cellScale * levelTilesY + uiHeight;

// Texture settings
const std::string backgroundTextureID = "normal_tetris_tiles";
const sf::IntRect backgroundTileTextureRect = sf::IntRect(0, 24, cellPixelSize, cellPixelSize);

inline std::unordered_map<std::string, std::string> textureNamePathMap {
    {"normal_tetris_tiles", "assets/Normal Tetris Tiles.png"},
    {"ui_test", "assets/UI Test.png"},
    {"ui_bg", "assets/UI BG.png"},
    {"full_heart", "assets/Heart.png"},
    {"items", "assets/Items.png"}
};

inline std::unordered_map<int, std::string> levelIndexTextureIDMap {
    {0, "normal_tetris_tiles"},
};

// Font settings
inline std::unordered_map<std::string, std::string> fontNamePathMap {
    {"ibm_bios", "assets/Fonts/AcPlus_IBM_BIOS.ttf"},
};

const std::string ldtkProjectPath = "assets/tetris_descent.ldtk";

// inline std::unordered_map<std::string, std::string> textureNamePathMap {
//         {"normal_tetris_tiles", "../assets/Normal Tetris Tiles.png"},
//         {"ui_test", "../assets/UI Test.png"},
//         {"ui_bg", "../assets/UI BG.png"},
//         {"full_heart", "../assets/Heart.png"},
//         {"items", "../assets/Items.png"}
// };
//
// inline std::unordered_map<int, std::string> levelIndexTextureIDMap {
//         {0, "normal_tetris_tiles"},
//     };
//
// // Font settings
// inline std::unordered_map<std::string, std::string> fontNamePathMap {
//         {"ibm_bios", "../assets/Fonts/AcPlus_IBM_BIOS.ttf"},
//     };
//
