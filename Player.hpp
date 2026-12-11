#pragma once

#include <SFML/Graphics.hpp>

class Player{
    private:
        sf :: RectangleShape shape;
        float speed;
    
    public:
        Player();
        void move(sf :: Vector2f movement, float dt);
        void keepInsideWindow(sf :: Vector2u windowSize);
        void draw(sf :: RenderWindow& window) const;
        sf :: Vector2f getPosition() const;
        sf :: FloatRect getBounds() const;
        void setSpeed(float newSpeed);
        void setColor(sf :: Color color);
        void reset();

};