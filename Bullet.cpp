#include "Bullet.hpp"
#include <cmath>

Bullet :: Bullet(sf :: Vector2f startPosition, sf :: Vector2f bulletDirection ) : direction(bulletDirection.normalized()), speed(500.f) {

    float angle = std :: atan2(direction.y, direction.x);
    shape.setRotation(sf :: radians(angle));

    shape.setSize({10.f, 5.f});
    shape.setOrigin({5.f,2.5f});
    shape.setPosition(startPosition);
    shape.setFillColor(sf :: Color :: Yellow);
}

sf :: FloatRect Bullet :: getBounds() const{
    return shape.getGlobalBounds();
}

void Bullet :: move(float dt){
    shape.move(direction*speed*dt);
}

void Bullet :: draw(sf :: RenderWindow& window) const{
    window.draw(shape);
}

bool Bullet :: isOffScreen(sf :: Vector2u windowSize) const{
    sf :: FloatRect bounds = shape.getGlobalBounds();
    return bounds.position.x>windowSize.x || 
    bounds.position.x+bounds.size.x < 0 ||
    bounds.position.y+bounds.size.y < 0 ||
    bounds.position.y > windowSize.y;
}