# pragma once

namespace engine
{
    class Scene;

    // TODO: Refactor positions (clarify world position, local position, etc.) 
    class GameObject
    {
    public:
        GameObject(const sf::Vector2f& position, const float rotationInRadians, sf::Vector2f size, const sf::Texture& texture)
            : _texture(texture), _position(position), _rotationInRadians(rotationInRadians), _size(size)
        {
        }

        virtual void update(Scene& scene, float deltaTime) = 0;

        void move(const sf::Vector2f& offset)
        {
            _position += offset;
        }

        void setPosition(const sf::Vector2f& position)
        {
            _position = position;
        }

        sf::FloatRect getBounds() const
        {
            return {getWorldPosition(), getSize()};
        }
        
        sf::Vector2f getWorldPosition() const
        {
            auto pos = getPosition();
            auto size = getSize();
            return {pos.x * size.x, pos.y * size.y};
        }

        sf::Vector2f getPosition() const
        {
            return _position;
        }

        float getRotationInRadians() const
        {
            return _rotationInRadians;
        }

        sf::Texture& getTexture()
        {
            return _texture;
        }

        sf::Vector2f getSize() const
        {
            return _size;
        }

    private:
        sf::Texture _texture;
        sf::Vector2f _position;
        float _rotationInRadians;
        sf::Vector2f _size;
    };
}
