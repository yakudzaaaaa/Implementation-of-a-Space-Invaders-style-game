#pragma once
#include <SFML/Graphics.hpp>
#include "Player.h"
#include "InvaderGrid.h"
#include "Bullet.h"
#include <vector>
#include <string>

class Game {
public:
    Game();
    void run();

private:
    struct ShieldBlock {
        sf::RectangleShape shape;
        bool intact = true;
    };

    struct MysteryShip {
        bool flying = false;
        float x = 0.f;
        float direction = 1.f;
        float secondsUntilNextFlight = 12.f;
    };

    void processEvents();
    void handleKeyPress(sf::Keyboard::Key key);
    void handleKeyRelease(sf::Keyboard::Key key);

    void updateWorld(float deltaTime);
    void updateMysteryShip(float deltaTime);
    void fireEnemyBullets(float deltaTime);

    float enemyFireInterval() const;
    void moveBullets(float deltaTime);
    void removeFinishedBullets();

    void resolveBulletHits();
    void checkPlayerBulletHits(Bullet& bullet);
    void checkEnemyBulletHits(Bullet& bullet);

    bool hitMysteryShip(Bullet& bullet);
    bool hitInvader(Bullet& bullet);
    bool hitPlayer(Bullet& bullet);
    bool hitShield(Bullet& bullet);

    sf::FloatRect mysteryShipBounds() const;

    void startNewGame();
    void startNextWave();
    void endGame();
    void buildShields();

    void drawFrame();
    void drawShields();
    void drawMysteryShip();
    void drawInvaders();
    void drawPlayer();
    void drawBullets();
    void drawHud();
    void drawGameOverScreen();
    void drawText(const std::string& text, unsigned fontSize, float x, float y, sf::Color color, bool centered = false);


    sf::RenderWindow window_;
    Player player_;
    InvaderGrid invaders_;

    std::vector<Bullet> bullets_;
    std::vector<ShieldBlock> shieldBlocks_;

    MysteryShip mysteryShip_;
    sf::Font font_;
    sf::Text text_;
    sf::RectangleShape darkOverlay_;

    bool gameOver_ = false;
    int score_ = 0;
    int highScore_ = 0;
    int waveNumber_ = 1;
    
    float elapsedTime_ = 0.f;
    float enemyFireCooldown_ = 1.f;
    sf::Clock frameClock_;
};