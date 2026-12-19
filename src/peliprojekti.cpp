#include <thread>

#include "engine/application.h"
#include "engine/config.h"
#include "engine/input.h"
#include "engine/tetrominoes.h"
#include "engine/timer.h"
#include "LDtkLoader/Project.hpp"

class TetrisDescentApplication : public engine::Application
{
public:
    TetrisDescentApplication(const std::string& windowTitle, const int screenSizeX, const int screenSizeY)
        : Application(windowTitle, screenSizeX, screenSizeY),
        _playerMoveDownTimer(engine::Timer(playerMoveDownDelayNormal)),
        _playerMoveHorizontalTimer(engine::Timer(playerMoveHorizontalDelay))
    {
        loadAssets();
        setHealth(3);
        setScore(0);
        changeLevel(0);

        engine::TetrominoFactory factory(getTextureByID("normal_tetris_tiles"));
        engine::Tetromino tetromino = factory.createTetromino(engine::TetrominoType::T);
        _playerTetromino = std::make_shared<engine::Tetromino>(tetromino);
        _playerTetromino->setPosition( {4, 1} );
    }

    void update(engine::Scene& scene, float deltaTime) override
    {
        engine::Level& level = scene.getLevel();
        const std::vector<engine::Tile> tiles = level.getTiles();

        _playerTetromino->updateStasisTimer(deltaTime);
        if(!_playerTetromino->isStatisTimerElapsed()) // Allow movement only when stasis timer is running
        {
            // Move down
            bool isHoldingDown = engine::Input::isHoldingDown();
            float moveDownDelay = isHoldingDown ? playerMoveDownDelayFast : playerMoveDownDelayNormal;
            _playerMoveDownTimer.update(deltaTime);
            if (_playerMoveDownTimer.hasElapsed())
            {
                _playerTetromino->move({0, 1}, tiles);
                _playerMoveDownTimer.reset(moveDownDelay);
            }

            // Move horizontally
            int horizontalMoveDirection = engine::Input::getHorizontalInputDirection();
            _playerMoveHorizontalTimer.update(deltaTime);
            if (_playerMoveHorizontalTimer.hasElapsed())
            {
                _playerTetromino->move({horizontalMoveDirection, 0}, tiles);
            
                _playerMoveHorizontalTimer.reset();
            }

            // Rotate
            bool isRotateLeft = engine::Input::isRotateLeft();
            if(isRotateLeft && !_previousRotateInputState)
            {
                _playerTetromino->rotate(scene.getLevel().getTiles(), true);
                _previousRotateInputState = true;
            }
            else
            {
                bool isRoteRight = engine::Input::isRotateRight();
                if(isRoteRight && !_previousRotateInputState)
                {
                    _playerTetromino->rotate(scene.getLevel().getTiles(), false);
                    _previousRotateInputState = true;
                }
                else if (!isRotateLeft && !isRoteRight)
                {
                    _previousRotateInputState = false;
                }
            }
        }

        checkForItemCollisions(scene);
        
        // Check if the players tetromino has reached the bottom
        if(_playerTetromino->isBelowBottom())
        {
            // Reset player tetromino position
            _playerTetromino->setPosition( {_playerTetromino->getCenter().x+1, 1} );
        
            // Load new level
            changeLevel(_currentLevelIndex + 1);
        }
        
        if(_playerTetromino->isStatisTimerElapsed() && !_previousStasisTimerState)
        {
            _previousStasisTimerState = true;
        
            // Remove one heart
            takeDamage(1);
        
            if(_health <= 0) // Game over
            {
                _renderGameOverScreen = true;
            }
        
            // Add players current tetromino to the level
            for (const auto& tile : _playerTetromino->getTiles())
            {
                level.getTiles().push_back(tile);
            }

            // Spawn a new tetromino
            engine::TetrominoFactory factory(getTextureByID("normal_tetris_tiles"));

            engine::TetrominoType tetrominoType;
            switch (_health)
            {
                case 2: tetrominoType = engine::TetrominoType::T; break;
                case 1: tetrominoType = engine::TetrominoType::L; break;
                default: tetrominoType = engine::TetrominoType::L; break;
            }
            engine::Tetromino tetromino = factory.createTetromino(tetrominoType);
            
            _playerTetromino = std::make_shared<engine::Tetromino>(tetromino);
            
            // Player can only respawn in the first level, so placing the tetromino in the middle of the screen is fine
            _playerTetromino->setPosition({ 4, 1 }); 
        
            // Reset stasis
            _previousStasisTimerState = false;
        }

        // Check for Tetris
        level.clearTetrisRows();

        // Move all tiles down
        level.moveAllTilesDown();
    }

    void render(engine::Scene& scene, engine::SFMLRenderer& renderer) override
    {
        clearScreen(renderer);
        renderBackground(renderer);
        renderLevel(renderer);
        renderPlayerTetronimo(renderer);
        renderUI(renderer);
    }

private:
    sf::Font _font;
    std::unordered_map<std::string, sf::Texture> _textures;
    ldtk::Project _ldtkProject;
    int _health;
    int _score;

    int _worldIndex = 0;
    int _previousLevelIndex;
    int _currentLevelIndex;

    std::shared_ptr<engine::Tetromino> _playerTetromino;
    engine::Timer _playerMoveDownTimer;
    engine::Timer _playerMoveHorizontalTimer;
    bool _previousRotateInputState = false;
    bool _previousStasisTimerState = false;

    bool _renderGameOverScreen = false;
    bool _renderVictoryScreen = false;

    void loadAssets()
    {
        // Fonts
        _font.loadFromFile(fontNamePathMap["ibm_bios"]);
        
        // Textures
        _textures = _renderer.loadTextures(textureNamePathMap);
        for (auto [id, texture] : _textures) texture.setSmooth(false); // For pixel art

        // LDtk project
        _ldtkProject.loadFromFile(ldtkProjectPath);
    }

    bool checkForItemCollisions(engine::Scene scene)
    {
        std::vector<std::shared_ptr<engine::Item>>& items = scene.getLevel().getItems();
        
        for (const auto& tile : _playerTetromino->getTiles())
        {
            for (const auto& item : items)
            {
                if (tile.arrayPos == item->arrayPos)
                {
                    setScore(_score + 1000);

                    item->arrayPos = {999999, 999999};
                    item->worldPos = {999999, 999999};

                    
                    return true;
                }
            }
        }
    }  
 
    void updateCurrentLevelIndex(int newLevelIndex)
    {
        _previousLevelIndex = _currentLevelIndex;
        _currentLevelIndex = newLevelIndex;
    }

    const ldtk::World* getLDtkWorld() const
    {
        return &_ldtkProject.allWorlds()[_worldIndex];
    }

    const ldtk::Level* getLDtkLevel(int levelIndex) const
    {
        const ldtk::World& world = _ldtkProject.allWorlds()[_worldIndex];
        auto currentLevel = &world.allLevels()[levelIndex];

        return currentLevel;
    }

    void loadTilesFromLDtkLevel(const ldtk::Level& level)
    {
        const ldtk::Layer& nonStaticTileLayer = level.getLayer("NonStaticGrid");
        const ldtk::Layer& levelTileLayer = level.getLayer("Tiles");
        const ldtk::Tileset& tileSet = levelTileLayer.getTileset();
        constexpr int uiHeightOffset = uiHeight / cellScale;

        for (const ldtk::Tile& levelTile : levelTileLayer.allTiles())
            {
            auto gridPos = levelTile.getGridPosition();
            auto tilePos = levelTile.getPosition();
            auto tileTextureRect = levelTile.getTextureRect();
            auto tileTexturePos = tileSet.getTileTexturePos(levelTile.tileId);
        
            int x = gridPos.x;
            int y = gridPos.y;

            bool isStatic = nonStaticTileLayer.getIntGridVal(x, y).value != 1;

            engine::Tile newTile {
                {x, y},
                {static_cast<float>(tilePos.x), static_cast<float>(tilePos.y) + uiHeightOffset},
                getLevelTexture(_currentLevelIndex),
                sf::IntRect(sf::IntRect(tileTexturePos.x, tileTexturePos.y, tileTextureRect.width, tileTextureRect.height)),
                isStatic
            };

            _scene.getLevel().getTiles().push_back(newTile);
        }

        const ldtk::Layer& items = level.getLayer("Items");

        for (auto& item : items.allEntities())
        {
            const auto itemGridPos = item.getGridPosition();
            const auto itemPos = item.getPosition();
            const auto itemTextureRect = item.getTextureRect();

            engine::Item newItem {
                {itemGridPos.x, itemGridPos.y},
                {static_cast<float>(itemPos.x), static_cast<float>(itemPos.y  + uiHeightOffset)},
                getTextureByID("items"),
                sf::IntRect(sf::IntRect(itemTextureRect.x, itemTextureRect.y, itemTextureRect.width, itemTextureRect.height))
            };

            _scene.getLevel().getItems().push_back(std::make_shared<engine::Item>(newItem));
        }
        
    }

    void clearCurrentLevel()
    {
        _scene.getLevel().getTiles().clear();
        _scene.getLevel().getItems().clear();
    }

    void changeLevel(int newLevelIndex)
    {
        if(newLevelIndex < 0)
        {
            std::cerr << "Error: Level index out of bounds\n";
            return;
        }

        size_t lastLevelIndex = getLDtkWorld()->allLevels().size() - 1;
        if(newLevelIndex > lastLevelIndex)
        {
            // Player has won the game!
            _renderVictoryScreen = true;
            
            return;
        }

        updateCurrentLevelIndex(newLevelIndex);
        auto newLevel = getLDtkLevel(newLevelIndex);
        clearCurrentLevel();
        loadTilesFromLDtkLevel(*newLevel);
    }

    void clearScreen(engine::SFMLRenderer& renderer)
    {
        renderer.clearScreen(sf::Color::Black);
    }

    void renderBackground(engine::SFMLRenderer& renderer)
    {
        const auto normalTetrisTilesTexture = getTextureByID(backgroundTextureID);
        
        for (int x = 0; x < levelTilesX; x++)
        {
            for (int y = 0; y < levelTilesY; y++)
            {
                renderer.renderSprite(
                   {static_cast<float>(x * cellPixelSize), static_cast<float>(y * cellPixelSize + uiPixelHeight)},
                   {static_cast<float>(cellPixelSize) * cellScale, static_cast<float>(cellPixelSize) * cellScale},
                   0.0f,
                   normalTetrisTilesTexture,
                   backgroundTileTextureRect
               );
            }    
        }
    }

    void renderTile(engine::SFMLRenderer& renderer, const engine::Tile& tile)
    {
        renderer.renderSprite(
            tile.worldPos,
            {static_cast<float>(cellPixelSize) * cellScale, static_cast<float>(cellPixelSize) * cellScale},
            0.0f,
            tile.texture,
            tile.textureRect
        );
    }

    void renderItem(engine::SFMLRenderer& renderer, const std::shared_ptr<engine::Item>& item)
    {
        renderer.renderSprite(
            item->worldPos,
            {static_cast<float>(cellPixelSize) * cellScale, static_cast<float>(cellPixelSize) * cellScale},
            0.0f,
            item->texture,
            item->textureRect
        );
    }
    
    void renderLevel(engine::SFMLRenderer& renderer)
    {
        for (const auto& tile : _scene.getLevel().getTiles()) {
            renderTile(renderer, tile);
        }

        for ( const auto& item : _scene.getLevel().getItems() )
        {
            renderItem(renderer, item);
        }
    }

    void renderPlayerTetronimo(engine::SFMLRenderer& renderer)
    {
        for (const auto& tile : _playerTetromino->getTiles()) {
            renderTile(renderer, tile);
        }    
    }
    
    void renderUI(engine::SFMLRenderer& renderer)
    {
        // UI Background
        renderer.renderSprite( {0,0}, {screenPixelWidth,uiHeight}, 0.0f, getTextureByID("ui_bg"));

        // Score
        float offset = cellPixelSize*cellScale + 0.33f * cellPixelSize * cellScale;
        renderer.renderText( {offset / 2, offset * 1.33f}, std::to_string(_score + 10000000).substr(1), _font, cellPixelSize * cellScale * 0.66f, sf::Color::Yellow, false);

        // Health
        for (int i = 0; i < _health; i++)
        {
            renderer.renderSprite( {5.0f * cellScale * (i+1) + cellScale * 4 * i, 5 * cellScale}, {8 * cellScale, 8 * cellScale}, 0.0f, getTextureByID("full_heart"));
        }

        // Game Over / Victory screen
        if(_renderVictoryScreen)
        {
            renderer.renderRectangle({0, 0}, {screenPixelHeight, screenPixelHeight}, sf::Color::Black);
            renderer.renderText( {screenPixelWidth / 2, screenPixelHeight / 2 - 50}, "YOU WIN!", _font, 48, sf::Color::White, true);
            renderer.renderText( {screenPixelWidth / 2, screenPixelHeight / 2 + 50}, "SCORE: " + std::to_string(_score), _font, 24, sf::Color::Yellow, true);
        }
        else if(_renderGameOverScreen)
        {
            renderer.renderRectangle({0, 0}, {screenPixelHeight, screenPixelHeight}, sf::Color::Black);
            renderer.renderText( {screenPixelWidth / 2, screenPixelHeight / 2}, "GAME OVER", _font, 48, sf::Color::Red, true);
        }
    }

    void heal(int amount)
    {
        setHealth(_health + amount);
    }

    void takeDamage(int damage)
    {
        setHealth(_health - damage);
    }

    void setHealth(int newHealth)
    {
        _health = std::clamp(newHealth, 0, 3);
    }
    
    void setScore(int newScore)
    {
        _score = std::clamp(newScore, 0, 9999999);
    }

    sf::Texture getTextureByID(const std::string& textureID)
    {
        return _textures[textureID];
    }

    sf::Texture getLevelTexture(int levelIndex)
    {
        if(levelIndexTextureIDMap.find(levelIndex) == levelIndexTextureIDMap.end())
        {
            return getTextureByID("normal_tetris_tiles");
        }
        
        const auto levelTextureID = levelIndexTextureIDMap[levelIndex];
        return getTextureByID(levelTextureID);
    }
};

int main()
{
    TetrisDescentApplication app(windowTitle,screenPixelWidth,screenPixelHeight);
    app.run();
    return 0;
}