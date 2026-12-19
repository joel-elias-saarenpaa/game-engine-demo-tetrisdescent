#pragma once
#include "SFML/Window/Keyboard.hpp"

namespace engine
{

class Input
{
public:
    static int getHorizontalInputDirection()
    {
        if (isKeyPressed(sf::Keyboard::A) || isKeyPressed(sf::Keyboard::Left))
        {
            return -1;
        }
        
        if (isKeyPressed(sf::Keyboard::D) || isKeyPressed(sf::Keyboard::Right))
        {
            return 1;
        }

        return 0;
    }

    static bool isHoldingDown()
    {
        return isKeyPressed(sf::Keyboard::S) || isKeyPressed(sf::Keyboard::Down);        
    }

    static bool isRotateRight()
    {
        return isKeyPressed(sf::Keyboard::X);
    }

    static bool isRotateLeft()
    {
        return isKeyPressed(sf::Keyboard::Z);
    }
    
private:
    static bool isKeyPressed(const sf::Keyboard::Key key)
    {
        return sf::Keyboard::isKeyPressed(key);
    }
};

}

