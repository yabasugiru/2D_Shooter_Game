    #include "Player.hpp"

    Player :: Player() : speed(200.f){

        shape.setSize({80.f, 40.f});
        shape.setOrigin({40.f, 20.f});
        shape.setPosition({200.f, 300.f});
        shape.setFillColor(sf :: Color :: White);
    }

    void Player :: setSpeed(float newSpeed){
        speed = newSpeed;   
    }

    void Player :: move(sf :: Vector2f movement, float dt){
        shape.move(movement*speed*dt);
    }

    void Player :: keepInsideWindow(sf :: Vector2u windowSize){
        sf :: FloatRect bounds = shape.getGlobalBounds();

        if(bounds.position.x < 0.f){
            shape.move({-bounds.position.x, 0.f});
        }
        if(bounds.position.x+bounds.size.x > windowSize.x){
            shape.move({windowSize.x - (bounds.position.x+bounds.size.x), 0.f});
        }
        if(bounds.position.y < 0.f){
            shape.move({0.f, -bounds.position.y});
        }
        if(bounds.position.y+bounds.size.y > windowSize.y){
            shape.move({0.f, windowSize.y - (bounds.position.y+bounds.size.y)});
        }
    }

    sf :: Vector2f Player :: getPosition() const{
        return shape.getPosition();
    }

    sf :: FloatRect Player :: getBounds() const{
        return shape.getGlobalBounds();
    }

    void Player :: reset(){
        shape.setPosition({400.f, 300.f});
        shape.setFillColor(sf :: Color :: White);
    }

    void Player :: setColor(sf :: Color color){
        shape.setFillColor(color);
    }

    void Player :: draw(sf :: RenderWindow& window) const{
        window.draw(shape);   
    }