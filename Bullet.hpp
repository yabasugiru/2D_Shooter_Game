#pragma once

#include <SFML/Graphics.hpp>

class Bullet{
    private :
        sf :: RectangleShape shape;
        sf :: Vector2f direction;
        float speed;
    
    public :
        Bullet(sf :: Vector2f startPosition, sf :: Vector2f bulletDirection);

        void move(float dt);
        void draw(sf :: RenderWindow& window) const;
        bool isOffScreen(sf :: Vector2u windowSize) const;
        sf :: FloatRect getBounds() const;
};