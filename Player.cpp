    #include "Player.hpp"

    Player :: Player() : texture("assets/texture/player_idle.png"),
                         sprite(texture),
                            speed(200.f){

        sprite.setTextureRect(sf :: IntRect({0, 0}, {32, 32}));
        sprite.setScale({4.f, 4.f});
        sprite.setOrigin({16.f, 16.f});
        sprite.setPosition({200.f, 300.f});
    }

    void Player :: setSpeed(float newSpeed){
        speed = newSpeed;   
    }

    void Player :: updateAnimation(float dt){
        animationTimer += dt;
        if(animationTimer >= frameDuration){
            animationTimer -= frameDuration;
            currentFrame++;
            if(currentFrame >= frameCount){
                currentFrame = 0;
            }
            int row = static_cast<int>(currentDirection);
            sprite.setTextureRect(sf :: IntRect({currentFrame*32, row*32}, {32, 32}));
        }
    }

    void Player :: move(sf :: Vector2f movement, float dt){
        if(movement.x > 0){
            currentDirection = Direction :: Right;
        }
        else if(movement.x < 0){
            currentDirection = Direction :: Left;
        }
        else if(movement.y > 0){
            currentDirection = Direction :: Down;
        }
        else if(movement.y < 0){
            currentDirection = Direction :: Up;
        }
        sprite.move(movement*speed*dt);
    }

    void Player :: keepInsideWindow(sf :: Vector2u windowSize){
        sf :: FloatRect bounds = sprite.getGlobalBounds();

        if(bounds.position.x < 0.f){
            sprite.move({-bounds.position.x, 0.f});
        }
        if(bounds.position.x+bounds.size.x > windowSize.x){
            sprite.move({windowSize.x - (bounds.position.x+bounds.size.x), 0.f});
        }
        if(bounds.position.y < 0.f){
            sprite.move({0.f, -bounds.position.y});
        }
        if(bounds.position.y+bounds.size.y > windowSize.y){
            sprite.move({0.f, windowSize.y - (bounds.position.y+bounds.size.y)});
        }
    }

    sf :: Vector2f Player :: getPosition() const{
        return sprite.getPosition();
    }

    sf :: FloatRect Player :: getBounds() const{
        return sprite.getGlobalBounds();
    }

    void Player :: reset(){
        sprite.setPosition({400.f, 300.f});
        sprite.setColor(sf :: Color :: White);
    }

    void Player :: setColor(sf :: Color color){
        sprite.setColor(color);
    }

    void Player :: draw(sf :: RenderWindow& window) const{
        window.draw(sprite);   
    }