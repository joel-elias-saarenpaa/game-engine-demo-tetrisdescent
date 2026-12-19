#pragma once
#include <vector>

#include "SFML/Graphics/Rect.hpp"

namespace engine
{
    class Collisions
    {
    public:
        static bool isOutOfBounds(const sf::FloatRect& bounds, const sf::Vector2f& position)
        {
            return !bounds.contains(position);
        }

        static bool isOutOfBounds(const sf::FloatRect& bounds, const sf::FloatRect& rect)
        {
            auto topLeft = rect.getPosition();
            if (isOutOfBounds(bounds, topLeft)) return true;
            auto topRight = rect.getPosition() + sf::Vector2f(rect.width, 0);
            if (isOutOfBounds(bounds, topRight)) return true;
            auto bottomLeft = rect.getPosition() + sf::Vector2f(0, rect.height);
            if (isOutOfBounds(bounds, bottomLeft)) return true;
            auto bottomRight = rect.getPosition() + sf::Vector2f(rect.width, rect.height);
            if (isOutOfBounds(bounds, bottomRight)) return true;

            return false;
        }

        static bool isColliding(const sf::Vector2f& position, const sf::FloatRect& rect)
        {
            return rect.contains(position);
        }
        
        // AABB Collision
        static bool isColliding(const sf::FloatRect& a, const sf::FloatRect& b)
        {
            return a.intersects(b);
        }

        static bool isCollidingWithAny(const sf::Vector2f& position, const std::vector<sf::FloatRect>& rects)
        {
            for (const auto& r : rects)
            {
                if (r.contains(position))
                {
                    return true;
                }
            }

            return false;
        }

        static bool isCollidingWithAny(const sf::FloatRect& rect, const std::vector<sf::FloatRect>& rects)
        {
            for (const auto& r : rects)
            {
                if (isColliding(rect, r))
                {
                    return true;
                }
            }

            return false;
        }
    };
}
