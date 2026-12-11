#include "Enemy.hpp"
Enemy :: Enemy(sf :: Vector2f startPosition, enum EnemyType type) : shape({80.f, 40.f}) {
    switch(type){
        case EnemyType :: Normal :
            speed = 100.f;
            health = 1;
            shape.setFillColor(sf :: Color :: Red);
            break;
        case EnemyType :: Fast :
            speed = 170.f;
            health = 1;
            shape.setFillColor(sf :: Color :: Yellow);
            break;
        case EnemyType :: Tank :
            speed = 60.f;
            health = 3;
            shape.setFillColor(sf :: Color :: Blue);
            break;
    }
    baseSpeed = speed;
    shape.setOrigin({40.f, 20.f});
    shape.setPosition(startPosition);
}

void Enemy :: addDifficulty(float multiplier){
    speed = baseSpeed * multiplier;
}

void Enemy :: move(float dt, sf :: Vector2f playerPosition){
    if(knockbackTimer > 0.f){
        shape.move(knockbackVelocity * dt);

        knockbackTimer -= dt;

        if(knockbackTimer <= 0.f){
            knockbackTimer = 0.f;
            knockbackVelocity = {0.f, 0.f};
        }
        return;
    }

    movement = playerPosition - shape.getPosition();
    if(movement != sf :: Vector2f{0.f,0.f}){
        movement = movement.normalized();
        shape.move(movement*speed*dt);
    }
}

void Enemy :: applyKnockback(sf :: Vector2f direction, float force, float duration){
    if(direction!= sf :: Vector2f{0.f, 0.f}){
        knockbackVelocity = direction.normalized()*force;
        knockbackTimer = duration;
    }
}

void Enemy :: takeDamage(int amount){
    health-=amount;
    if(health <= 0){
        health = 0;
    }

    if(health == 2){
        shape.setFillColor(sf :: Color(255, 140, 0));
    }
    else if(health == 1){
        shape.setFillColor(sf :: Color :: Red);
    }

}

bool Enemy :: isDead() const{
    return health <= 0;
}

void Enemy :: setSpeed(float newSpeed){
    speed = newSpeed;
}

void Enemy :: draw(sf :: RenderWindow& window) const{
    window.draw(shape);
}

sf :: FloatRect Enemy :: getBounds() const{
    return shape.getGlobalBounds();
}