# pragma once
#include <string>
#include <unordered_map>
#include <SFML/Graphics.hpp>

namespace engine
{
    class SFMLRenderer
    {
    public:
        SFMLRenderer(const std::string& windowTitle, int screenSizeX, int screenSizeY)
            : _window(sf::VideoMode(screenSizeX, screenSizeY), windowTitle)
        {
        }

        bool beginFrame()
        {
            return _window.isOpen();
        }

        void endFrame()
        {
            _window.display();
        }

        void clearScreen(const sf::Color& color)
        {
            _window.clear(color);
        }

        std::unordered_map<std::string, sf::Texture> loadTextures(const std::unordered_map<std::string, std::string>& namesAndPaths);

        void renderSprite(const sf::Vector2f& position, const sf::Vector2f& size, float rotation, const sf::Texture& texture);

        void renderSprite(const sf::Vector2f& position, const sf::Vector2f& size, float rotation, const sf::Texture& texture, const sf::IntRect& textureRect);

        void renderRectangle(const sf::Vector2f& position, const sf::Vector2f& size, const sf::Color& color);

        void renderText(const sf::Vector2f& position, const std::string& text, const sf::Font& font, unsigned int characterSize, const sf::Color& color, bool centered);

        sf::RenderWindow& getWindow()
        {
            return _window;
        }

    private:
        sf::RenderWindow _window;
    };
}
