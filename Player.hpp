#pragma once

#include <SFML/Graphics.hpp>

enum class Direction{
    Down,
    Up,
    Right,
    Left
};

class Player{
    private:
        int currentFrame = 0;
        int frameCount = 4;
        float animationTimer = 0.f;
        float frameDuration = 0.15f;
        Direction currentDirection = Direction :: Down;

        sf :: Texture texture;
        sf :: Sprite sprite;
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
        void updateAnimation(float dt);
        void reset();

};