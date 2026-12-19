#include <iostream>
#include <engine/sfml_renderer.h>

namespace engine
{
    std::unordered_map<std::string, sf::Texture> SFMLRenderer::loadTextures(const std::unordered_map<std::string, std::string>& namesAndPaths)
    {
        // Lataa kaikki annetut tekstuurit tiedoston polkujen perusteella ja palauta ne nimettyinä
        std::unordered_map<std::string, sf::Texture> textures;
        for (const auto& [name, filePath] : namesAndPaths)
        {
            sf::Texture texture;
            if(!texture.loadFromFile(filePath))
            {
                std::cerr << "Error loading texture: " << name << '\n';
            }
            
            textures[name] = texture;
        }
        return textures;
    }

    void SFMLRenderer::renderSprite(const sf::Vector2f& position, const sf::Vector2f& size, float rotation, const sf::Texture& texture)
    {
        sf::Sprite sprite;
        sprite.setTexture(texture);
        // float posX = position.x * size.x + size.x / 2.0f;
        // float posY = position.y * size.y + size.y / 2.0f;
        sprite.setPosition(position);
        double radiansToDegress = rotation * 180.0f / 3.14159265;
        sprite.setRotation(radiansToDegress);
        const float textureSizeX = static_cast<float>(texture.getSize().x);
        const float textureSizeY = static_cast<float>(texture.getSize().y);
        // sprite.setOrigin( textureSizeX / 2.0f, textureSizeY / 2.0f);
        sprite.setScale(size.x / textureSizeX, size.y / textureSizeY);
        _window.draw(sprite);
    }
    void SFMLRenderer::renderSprite(const sf::Vector2f& position, const sf::Vector2f& size, float rotation, const sf::Texture& texture, const sf::IntRect& textureRect)
    {
        sf::Sprite sprite;
        const float textureSizeX = static_cast<float>(textureRect.width);
        const float textureSizeY = static_cast<float>(textureRect.height);
        sprite.setTexture(texture);
        sprite.setTextureRect(textureRect);
        float posX = position.x * size.x / textureSizeX;
        float posY = position.y * size.y / textureSizeY;
        sprite.setPosition(posX, posY);
        double radiansToDegress = rotation * 180.0f / 3.14159265;
        sprite.setRotation(radiansToDegress);
        
        sprite.setScale(size.x / textureSizeX, size.y / textureSizeY);
        
        _window.draw(sprite);
    }

    void SFMLRenderer::renderRectangle(const sf::Vector2f& position, const sf::Vector2f& size, const sf::Color& color)
    {
        sf::RectangleShape rectangle;
        rectangle.setSize(size);
        rectangle.setPosition(position);
        rectangle.setFillColor(color);
        _window.draw(rectangle);
    }
    void SFMLRenderer::renderText(const sf::Vector2f& position, const std::string& text, const sf::Font& font, unsigned int characterSize, const sf::Color& color, const bool centered = false)
    {
        sf::Text sfText;
        sfText.setFont(font);
        sfText.setString(text);
        sfText.setCharacterSize(characterSize);
        sfText.setFillColor(color);
        if(centered)
        {
            sfText.setOrigin(sfText.getLocalBounds().width / 2.0f, sfText.getLocalBounds().height / 2.0f);
        }
        sfText.setPosition(position);
        _window.draw(sfText);
    }

}
