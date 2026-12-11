#pragma once
#include <SFML/Graphics.hpp>

enum class EnemyType{
    Normal, Fast, Tank
};

class Enemy{
    private:
        sf :: RectangleShape shape;
        sf :: Vector2f movement;
        float speed ;
        float baseSpeed;
        int health = 1;
        sf :: Vector2f knockbackVelocity{0.f, 0.f};
        float knockbackTimer = 0.f;
    
    public:
        Enemy(sf :: Vector2f startPosition, enum EnemyType type);

        void move(float dt, sf :: Vector2f playerPosition);
        void applyKnockback(sf :: Vector2f direction, float force = 350.f, float duration = 0.12f);
        void draw(sf :: RenderWindow& window) const;
        sf :: FloatRect getBounds() const;
        void takeDamage(int amount);
        bool isDead() const;
        void setSpeed(float newSpeed);
        void addDifficulty(float multiplier);
};