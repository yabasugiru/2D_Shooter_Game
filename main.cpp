    #include <SFML/Graphics.hpp>
    #include "Player.hpp"
    #include "Bullet.hpp"
    #include "Enemy.hpp"
    #include <vector>
    #include <cmath>
    #include <string>
    #include <cstdlib>
    #include <random>
    #include <array>
    
enum class GameState{
    MainMenu,
    Playing,
    Paused,
    GameOver
};    

void resetGame(
Player& player,
    std::vector<Bullet>& bullets,
    std::vector<Enemy>& enemies,
    int& score,
    int& playerHealth,
    int& waveNumber,
    int& enemiesperWave,
    int& enemiesSpawned,
    float& shootTimer,
    float& spawnTimer,
    float& damageTimer,
    float& flashTimer,
    float& waveBreakTimer,
    bool& waveBreak,
    sf::Text& scoreText,
    sf::Text& healthText,
    sf::Text& waveText,
    sf::RectangleShape& healthBar
){
    player.reset();
    bullets.clear();
    enemies.clear();

    score = 0;
    playerHealth = 100;

    waveNumber = 1;
    enemiesperWave = 5;
    enemiesSpawned = 0;

    shootTimer = 0.f;
    spawnTimer = 0.f;
    damageTimer = 0.f;
    flashTimer = 0.f;
    waveBreakTimer = 0.f;
    waveBreak = false;

    scoreText.setString("Score : 0");
    healthText.setString("Health : 100");
    waveText.setString("Wave : 1");

    healthBar.setSize({200.f, 18.f});
    healthBar.setFillColor(sf::Color::Green);
}


    bool isMouseOver(const sf :: Text& text, const sf :: RenderWindow& window){
        sf :: Vector2i mousePixel = sf :: Mouse :: getPosition(window);
        sf :: Vector2f mousePosition = window.mapPixelToCoords(mousePixel);

        return text.getGlobalBounds().contains(mousePosition);
    }

    bool isColliding(sf::FloatRect a, sf::FloatRect b)
    {
        return a.position.x < b.position.x + b.size.x &&
            a.position.x + a.size.x > b.position.x &&
            a.position.y < b.position.y + b.size.y &&
            a.position.y + a.size.y > b.position.y;
    }


    int main()
    {
        sf::RenderWindow window(
            sf::VideoMode({800, 600}),
            "2D Shooter"
        );

        Player player;

        sf :: Clock clock;

        std :: vector<Bullet> bullets;
        std :: vector<Enemy> enemies;

        int waveNumber = 1 ;
        int enemiesperWave = 5;
        int enemiesSpawned = 0;
        float waveBreakTimer = 0.f;

        float shootTimer = 0.f; 
        float spawnTimer = 0.f;
        float damageTimer = 0.f;
        float flashTimer = 0.f;

        int score = 0;
        int playerHealth = 100;
        bool waveBreak = false;

        GameState gamestate = GameState :: MainMenu;


        sf :: Font font;
        if(!font.openFromFile("assets/DejaVuSans.ttf")){
            return -1;
        }

        sf :: Text pauseText(font, "Paused", 48);
        pauseText.setFillColor(sf :: Color :: Yellow);
        pauseText.setStyle(sf :: Text :: Bold);
        pauseText.setPosition({280.f, 200.f});

        sf :: Text resumeText(font, "RESUME", 30);
        resumeText.setFillColor(sf :: Color :: White);
        resumeText.setPosition({320.f, 300.f});

        sf :: Text mainMenuText(font, "MAIN MENU", 30);
        mainMenuText.setFillColor(sf :: Color :: White);
        mainMenuText.setPosition({295.f, 360.f});

        sf :: Text titleText(font, "War Survival", 56);
        titleText.setFillColor(sf :: Color :: Cyan);
        titleText.setStyle(sf :: Text :: Bold);
        titleText.setPosition({150.f, 150.f});

        sf :: Text startText(font, "START GAME", 32);
        startText.setFillColor(sf :: Color :: White);
        startText.setPosition({290.f, 300.f});

        sf :: Text quitText(font, "QUIT", 32);
        quitText.setFillColor(sf :: Color :: White);
        quitText.setPosition({355.f, 370.f});

        sf :: Text scoreText(font, "Score : 0", 24);
        scoreText.setFillColor(sf :: Color :: White);
        scoreText.setPosition({10.f, 20.f});

        sf :: Text healthText(font, "Health : 100", 24);
        healthText.setFillColor(sf :: Color :: Green);
        healthText.setPosition({10.f, 80.f});

        sf :: Text waveText(font, "Wave : 1", 24);
        waveText.setFillColor(sf :: Color :: Cyan);
        waveText.setPosition({10.f, 115.f});

        sf :: Text breakText(font, "Wave Cleared!", 32);
        breakText.setFillColor(sf :: Color :: Yellow);
        breakText.setPosition({270.f, 270.f});

        sf :: Text gameOverText(font, "GAME OVER", 48);
        gameOverText.setFillColor(sf :: Color :: Red);
        gameOverText.setPosition({235.f, 150.f});

        sf :: Text finalScoreText(font, "Final Score : 0", 28);
        finalScoreText.setFillColor(sf :: Color :: White);
        finalScoreText.setPosition({290.f, 230.f});

        sf :: Text finalWaveText(font, "Wave Reached : 1", 28);
        finalWaveText.setFillColor(sf :: Color :: Cyan);
        finalWaveText.setPosition({285.f, 275.f});

        sf :: Text retryText(font, "RETRY", 30);
        retryText.setFillColor(sf :: Color :: White);
        retryText.setPosition({345.f, 350.f});

        sf :: Text gameOverMenuText(font, "MAIN MENU", 30);
        gameOverMenuText.setFillColor(sf :: Color :: White);
        gameOverMenuText.setPosition({295.f, 410.f});

        sf :: RectangleShape healthBackground({200.f,18.f});
        healthBackground.setPosition({10.f,55.f});
        healthBackground.setFillColor(sf :: Color(60, 60, 60));

        sf :: RectangleShape healthBar({200.f, 18.f});
        healthBar.setPosition(healthBackground.getPosition());
        healthBar.setFillColor(sf :: Color :: Green);

        std :: random_device rd;
        std :: mt19937 rng(rd());

        while (window.isOpen()){
            while (const std::optional event = window.pollEvent()){
                if (event->is<sf::Event::Closed>()){
                    window.close();
                }
                if (const auto* resized = event->getIf<sf::Event::Resized>()){
                    sf::View view(sf::FloatRect(
                        {0.f, 0.f},
                        {
                            static_cast<float>(resized->size.x),
                            static_cast<float>(resized->size.y)
                        }   
                    ));

                    window.setView(view);
                }

                if(gamestate == GameState :: GameOver){
                    if(const auto* keyPressed = event -> getIf<sf :: Event :: KeyPressed>()){
                        if(keyPressed -> code == sf :: Keyboard :: Key :: R){
                            resetGame(
                                player, bullets, enemies,
                                score, playerHealth,
                                waveNumber, enemiesperWave, enemiesSpawned,
                                shootTimer, spawnTimer, damageTimer, flashTimer,
                                waveBreakTimer, waveBreak,
                                scoreText, healthText, waveText, healthBar);

                        gamestate = GameState :: Playing;
                        clock.restart();

                        }
                    }
                }

                if(const auto* mousePressed = event -> getIf<sf :: Event :: MouseButtonPressed>()){
                    if(mousePressed -> button == sf :: Mouse :: Button :: Left){
                        sf :: Vector2f mousePosition = window.mapPixelToCoords(mousePressed -> position);

                        if(gamestate == GameState :: MainMenu){
                            if(startText.getGlobalBounds().contains(mousePosition)){
                                resetGame(
                                    player, bullets, enemies,
                                    score, playerHealth,
                                    waveNumber, enemiesperWave, enemiesSpawned,
                                    shootTimer, spawnTimer, damageTimer, flashTimer,
                                    waveBreakTimer, waveBreak,
                                    scoreText, healthText, waveText, healthBar);
                                
                                gamestate = GameState :: Playing;
                                clock.restart();
                            }
                            else if(quitText.getGlobalBounds().contains(mousePosition)){
                                window.close();
                            }
                        }

                        else if(gamestate == GameState :: Paused){
                            if(resumeText.getGlobalBounds().contains(mousePosition)){
                                gamestate = GameState :: Playing;
                                clock.restart();
                            }
                            else if(mainMenuText.getGlobalBounds().contains(mousePosition)){
                                gamestate = GameState :: MainMenu;
                                clock.restart();
                            }
                        }

                        else if(gamestate == GameState :: GameOver){
                            if(retryText.getGlobalBounds().contains(mousePosition)){
                                resetGame(
                                    player, bullets, enemies,
                                    score, playerHealth,
                                    waveNumber, enemiesperWave, enemiesSpawned,
                                    shootTimer, spawnTimer, damageTimer, flashTimer,
                                    waveBreakTimer, waveBreak,
                                    scoreText, healthText, waveText, healthBar);
                                
                                gamestate = GameState :: Playing;
                                clock.restart();
                            }
                            else if(gameOverMenuText.getGlobalBounds().contains(mousePosition)){
                                resetGame(
                                    player, bullets, enemies,
                                    score, playerHealth,
                                    waveNumber, enemiesperWave, enemiesSpawned,
                                    shootTimer, spawnTimer, damageTimer, flashTimer,
                                    waveBreakTimer, waveBreak,
                                    scoreText, healthText, waveText, healthBar);

                                gamestate = GameState :: MainMenu;
                                clock.restart();
                            }
                        }
                    } 
                    

                }

                if(const auto* keyPressed = event -> getIf<sf :: Event :: KeyPressed>()){
                    if(keyPressed ->code == sf :: Keyboard :: Key :: Escape){
                        if(gamestate == GameState :: Playing){
                            gamestate = GameState :: Paused;
                            clock.restart();
                        }
                        else if(gamestate == GameState :: Paused){
                            gamestate = GameState :: Playing;
                            clock.restart();
                        }

                    }
                }
            }

            float dt = clock.restart().asSeconds();

        if(gamestate == GameState :: Playing){

            shootTimer+=dt;
            spawnTimer+=dt;
            damageTimer+=dt;

            if(flashTimer > 0){
                flashTimer-=dt;
                if(flashTimer <= 0.f){
                    flashTimer = 0.f;
                    player.setColor(sf :: Color :: White);
                }
            }

            player.updateAnimation(dt);

            sf :: Vector2f movement({0.f, 0.f});
            if (sf :: Keyboard :: isKeyPressed(sf :: Keyboard :: Key :: W))
            {
                movement.y-=1.f;
            }
            if (sf :: Keyboard :: isKeyPressed(sf :: Keyboard :: Key :: S))
            {
                movement.y+=1.f;
            }
            if (sf :: Keyboard :: isKeyPressed(sf :: Keyboard :: Key :: A))
            {
                movement.x-=1.f;
            }
            if (sf :: Keyboard :: isKeyPressed(sf :: Keyboard :: Key :: D))
            {
                movement.x+=1.f;
            }
            if(movement!=sf :: Vector2f({0.f, 0.f})){
                movement=movement.normalized();
                player.move(movement, dt);
            }
            
            player.keepInsideWindow(window.getSize());
            
            if (sf::Mouse::isButtonPressed(sf::Mouse::Button::Left) &&shootTimer >= 0.1f)
            {
                sf::Vector2i mousePixelPosition =sf::Mouse::getPosition(window);
                sf::Vector2f mousePosition =window.mapPixelToCoords(mousePixelPosition);
                sf :: Vector2f direction = mousePosition - player.getPosition();
                if (direction != sf :: Vector2f({0.f, 0.f})){
                    bullets.emplace_back(player.getPosition(), direction);
                }
                
                shootTimer = 0.f;   
            }

            sf::Vector2u windowSize = window.getSize();

            float width = static_cast<float>(windowSize.x);
            float height = static_cast<float>(windowSize.y);
            
            std :: uniform_int_distribution<int> sideDist(0,3);
            std :: uniform_real_distribution<float> xDist(0.f, width);
            std :: uniform_real_distribution<float> yDist(0.f,height);

            sf :: Vector2f spawnPosition;

            switch(sideDist(rng)){
                case 0:
                    spawnPosition = {xDist(rng), -21.f};
                    break;
                case 1:
                    spawnPosition = {xDist(rng), height + 21};
                    break;
                case 2:
                    spawnPosition = {-41.f, yDist(rng)};
                    break;
                case 3:
                    spawnPosition = {width + 41.f, yDist(rng)};
                    break;
            }

            float spawnInterval = 1.f - score*0.02f;
            if(spawnInterval <= 0.2f){
                spawnInterval = 0.2f;
            }

            if(spawnTimer >= spawnInterval && enemiesSpawned < enemiesperWave && !waveBreak){
                int typeRoll = std :: rand() % 100;
                EnemyType type;
                if(typeRoll < 60){
                    type = EnemyType :: Normal;
                }
                else if (typeRoll < 85){
                    type = EnemyType :: Fast;
                }
                else{
                    type = EnemyType :: Tank;
                }
                enemies.emplace_back(spawnPosition, type);
                float difficultyMultiplier = 1.f + (waveNumber - 1) * 0.1f;
                if(difficultyMultiplier > 1.8f){
                    difficultyMultiplier = 1.8f;
                }
                enemies.back().addDifficulty(difficultyMultiplier);

                enemiesSpawned++;
                spawnTimer = 0.f;
            }

            for(std :: size_t i=0;i<bullets.size();){
                bullets[i].move(dt);
                if(bullets[i].isOffScreen(windowSize)){
                    bullets.erase(bullets.begin()+i);
                }
                else{
                    ++i;
                }
            }

            for(Enemy&enemy : enemies){
                enemy.move(dt, player.getPosition());
            }

            for(Enemy& enemy : enemies){
                if(isColliding(player.getBounds(), enemy.getBounds()) && damageTimer >= 0.5){
                    playerHealth -= 10;
                    if(playerHealth <= 0){
                        playerHealth = 0;
                        finalScoreText.setString("Final Score : " + std :: to_string(score));
                        finalWaveText.setString("Wave Reached : " + std :: to_string(waveNumber));
                        gamestate = GameState :: GameOver;
                    }
                    healthText.setString("Health : " + std::to_string(playerHealth) + "/100");
                    player.setColor(sf :: Color :: Red);
                    flashTimer = 0.10f;
                    damageTimer = 0.f;
                    break;
                }
            }

            float healthPercentage = playerHealth/100.f;
            healthBar.setSize({200.f*healthPercentage, 18.f});

            if(healthPercentage > 0.5f){
                healthBar.setFillColor(sf :: Color :: Green);
            }
            else if(healthPercentage > 0.25f){
                healthBar.setFillColor(sf :: Color :: Yellow);
            }
            else{
                healthBar.setFillColor(sf :: Color :: Red);
            }

            for(std :: size_t i = 0; i < bullets.size();){
                bool bulletHit = false;
                
                for(std :: size_t j = 0; j < enemies.size(); ++j){
                    if(isColliding(bullets[i].getBounds(), enemies[j].getBounds())){
                        sf :: Vector2f bulletCenter = bullets[i].getBounds().position + (bullets[i].getBounds().size/2.f);
                        sf :: Vector2f enemyCenter = enemies[j].getBounds().position + (enemies[j].getBounds().size/2.f);
                        sf :: Vector2f knockbackDirection = enemyCenter - bulletCenter;
                        enemies[j].applyKnockback(knockbackDirection);

                        enemies[j].takeDamage(1);
                        bulletHit = true;
                        if(enemies[j].isDead()){
                            enemies.erase(enemies.begin()+j);
                            score++;
                            scoreText.setString("Score : " + std :: to_string(score));
                        }
                        break;
                    }
                }
            if(bulletHit){
                bullets.erase(bullets.begin()+i);
            }
            else{
                ++i;
            }
            }

            if(!waveBreak && enemiesSpawned >= enemiesperWave && enemies.empty()){
                waveBreak = true;
                waveBreakTimer = 3.f;
            }

            if(waveBreak){
                waveBreakTimer -= dt;

                if(waveBreakTimer <= 0.f){
                    waveNumber++;
                    waveText.setString("Wave : " + std :: to_string(waveNumber));
                    enemiesperWave+=3;
                    enemiesSpawned = 0;
                    spawnTimer = 0.f;

                    waveBreak = false;
                }
            }
        }

            window.clear();
            switch(gamestate){

                case GameState :: MainMenu:

                    if(isMouseOver(titleText, window)){
                        titleText.setFillColor(sf :: Color :: White);
                    }
                    else{
                        titleText.setFillColor(sf :: Color :: Cyan);
                    }
                    if(isMouseOver(startText, window)){
                        startText.setFillColor(sf :: Color :: White);
                    }
                    else{
                        startText.setFillColor(sf :: Color :: Cyan);
                    }                
                    if(isMouseOver(quitText, window)){
                        quitText.setFillColor(sf :: Color :: White);
                    }
                    else{
                        quitText.setFillColor(sf :: Color :: Cyan);
                    }

                    window.draw(titleText);
                    window.draw(startText);
                    window.draw(quitText);

                break;

                case GameState :: Playing:

                    for(Bullet& bullet : bullets){
                        bullet.draw(window);
                    }

                    for(Enemy& enemy : enemies){
                        enemy.draw(window);
                    }

                    player.draw(window);

                    window.draw(scoreText);
                    window.draw(healthText);
                    window.draw(healthBackground);
                    window.draw(healthBar);
                    window.draw(waveText);

                    if(waveBreak){
                        window.draw(breakText);
                    }

                break;
                
                case GameState :: Paused:

                    if(isMouseOver(resumeText, window)){
                        resumeText.setFillColor(sf :: Color :: White);
                    }
                    else{
                        resumeText.setFillColor(sf :: Color :: Cyan);
                    }
                    if(isMouseOver(mainMenuText, window)){
                        mainMenuText.setFillColor(sf :: Color :: White);
                    }
                    else{
                        mainMenuText.setFillColor(sf :: Color :: Cyan);
                    }

                    window.draw(pauseText);
                    window.draw(resumeText);
                    window.draw(mainMenuText);

                break;

                case GameState :: GameOver:
                
                    if(isMouseOver(retryText, window)){
                        retryText.setFillColor(sf :: Color :: White);
                    }
                    else{
                        retryText.setFillColor(sf :: Color :: Cyan);
                    }  
                    if(isMouseOver(gameOverMenuText, window)){
                        gameOverMenuText.setFillColor(sf :: Color :: White);
                    }
                    else{
                        gameOverMenuText.setFillColor(sf :: Color :: Cyan);
                    }    

                    window.draw(gameOverText);
                    window.draw(finalScoreText);
                    window.draw(finalWaveText);
                    window.draw(retryText);
                    window.draw(gameOverMenuText);

                break;
            }
        
            window.display();
        }
    return 0;
    }
    