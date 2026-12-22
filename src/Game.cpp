#include "Game.h"
#include <sstream>
#include <iomanip>
#include <cmath>
#include <algorithm>
#include <iostream>
#include <cstdlib>
#include <ctime>


const float WindowWidth = 800.f;
const float WindowHeight = 600.f;
const float FrameTimeLimit = 0.05f;

const float ShieldCellSize = 5.f;
const int ShieldRows = 9;
const int ShieldColumns = 14;
const float ShieldTop = 470.f;
const float ShieldCenterPositions[4] = {120.f, 306.f, 493.f, 680.f};
const int ArchFirstRow = 6;
const int ArchFirstColumn = 4;
const int ArchLastColumn = 9;

const float MysteryShipWidth = 46.f;
const float MysteryShipHeight = 12.f;
const float MysteryShipTop = 72.f;
const float MysteryShipDomeRadius = 10.f;
const float MysteryShipSpeed = 120.f;
const int MysteryShipPauseBase = 12;
const int MysteryShipPauseExtra = 8;
const int MysteryShipPoints[4] = {50, 100, 150, 300};

const float EnemyBulletBaseSpeed = 250.f;
const float EnemyBulletSpeedPerWave = 10.f;
const float BaseFireInterval = 1.1f;
const float MinFireInterval = 0.3f;
const float FireIntervalDecreasePerWave = 0.08f;
const float FireIntervalDecreasePerLostInvader = 0.01f;

const float TurretWidth = 8.f;
const float TurretHeight = 8.f;
const float BlinkFrequency = 10.f;
const float LifeIconWidth = 18.f;
const float LifeIconHeight = 7.f;
const float LifeIconSpacing = 24.f;
const float LifeIconLeft = 12.f;
const float LifeIconBottom = 18.f;

std::string formatScore(int value) {
    std::ostringstream stream;
    stream << std::setw(4) << std::setfill('0') << value;
    return stream.str();
}

bool isArchCutout(int row, int column) {
    return row >= ArchFirstRow && column >= ArchFirstColumn && column <= ArchLastColumn;
}

bool isCornerCutout(int row, int column) {
    if (row == 0) {
        return column < 2 || column > ShieldColumns - 3;
    }
    if (row == 1) {
        return column < 1 || column > ShieldColumns - 2;
    }
    return false;
}

Game::Game() {
    window_.create(sf::VideoMode(static_cast<unsigned>(WindowWidth), static_cast<unsigned>(WindowHeight)), "Space Invaders");
    player_ = Player(WindowWidth, WindowHeight);

    window_.setFramerateLimit(60);
    std::srand(static_cast<unsigned>(std::time(nullptr)));

    if (!font_.loadFromFile("C:/Windows/Fonts/consola.ttf") && !font_.loadFromFile("C:/Windows/Fonts/arial.ttf")) {
        std::cerr << "Font not found!\n";
    }

    text_.setFont(font_);

    darkOverlay_.setSize(sf::Vector2f(WindowWidth, WindowHeight));
    darkOverlay_.setFillColor(sf::Color(0, 0, 0, 160));

    buildShields();
}

void Game::run() {
    while (window_.isOpen()) {
        processEvents();
        float deltaTime = std::min(frameClock_.restart().asSeconds(), FrameTimeLimit);
        elapsedTime_ += deltaTime;
        updateWorld(deltaTime);
        drawFrame();
    }
}

void Game::processEvents() {
    sf::Event event;
    while (window_.pollEvent(event)) {
        if (event.type == sf::Event::Closed) {
            window_.close();
        } 
        if (event.type == sf::Event::KeyPressed) {
            handleKeyPress(event.key.code);
        }
        if (event.type == sf::Event::KeyReleased) {
            handleKeyRelease(event.key.code);
        }
    }
}

void Game::handleKeyPress(sf::Keyboard::Key key) {
    if (key == sf::Keyboard::Escape) {
        window_.close();
    }
    if (gameOver_) {
        if (key == sf::Keyboard::R) {
            startNewGame();
        }
        return;
    }
    if (key == sf::Keyboard::Left) {
        player_.startMovingLeft();
    }
    if (key == sf::Keyboard::Right) {
        player_.startMovingRight();
    }
    if (key == sf::Keyboard::Space) {
        player_.fire(bullets_);
    }
}

void Game::handleKeyRelease(sf::Keyboard::Key key) {
    if (gameOver_) return;
    if (key == sf::Keyboard::Left) {
        player_.stopMovingLeft();
    }
    if (key == sf::Keyboard::Right) {
        player_.stopMovingRight();
    }
}

void Game::updateWorld(float deltaTime) {
    if (gameOver_) return;
    player_.move(deltaTime);
    invaders_.move(deltaTime, WindowWidth);
    updateMysteryShip(deltaTime);
    fireEnemyBullets(deltaTime);
    moveBullets(deltaTime);
    removeFinishedBullets();
    resolveBulletHits();
    highScore_ = std::max(highScore_, score_);
    if (invaders_.isCleared()) {
        startNextWave();
        return;
    }
    if (player_.lives() <= 0 || invaders_.hasReachedPlayerLine(player_.shape().getPosition().y)){
        endGame();
    }
}

void Game::updateMysteryShip(float deltaTime) {
    if (!mysteryShip_.flying) {
        mysteryShip_.secondsUntilNextFlight -= deltaTime;
        if (mysteryShip_.secondsUntilNextFlight > 0.f) return;
        mysteryShip_.flying = true;
        mysteryShip_.direction = (std::rand() % 2 == 0) ? 1.f : -1.f;
        mysteryShip_.x = mysteryShip_.direction > 0 ? -MysteryShipWidth : WindowWidth + MysteryShipWidth;
        return;
    }
    mysteryShip_.x += MysteryShipSpeed * mysteryShip_.direction * deltaTime;
    if (mysteryShip_.x < -MysteryShipWidth * 2 || mysteryShip_.x > WindowWidth + MysteryShipWidth * 2) {
        mysteryShip_.flying = false;
        mysteryShip_.secondsUntilNextFlight = MysteryShipPauseBase + std::rand() % MysteryShipPauseExtra;
    }
}

void Game::fireEnemyBullets(float deltaTime){
    enemyFireCooldown_ -= deltaTime;
    if (enemyFireCooldown_ > 0.f) return;
    enemyFireCooldown_ = enemyFireInterval();
    int shooterIndex = invaders_.randomBottomInvaderIndex();
    if (shooterIndex == -1) return;
    const Invader& shooter = invaders_.invaders()[shooterIndex];
    float centerX = shooter.shape().getPosition().x + Invader::Width / 2.f;
    float bottomY = shooter.shape().getPosition().y + Invader::Height;
    float speed = EnemyBulletBaseSpeed + waveNumber_ * EnemyBulletSpeedPerWave;
    bullets_.emplace_back(centerX, bottomY, speed, true);
}

float Game::enemyFireInterval() const {
    float interval = BaseFireInterval - waveNumber_ * FireIntervalDecreasePerWave - (InvaderGrid::TotalCount - invaders_.aliveCount()) * FireIntervalDecreasePerLostInvader;
    return std::max(MinFireInterval, interval);
}

void Game::moveBullets(float deltaTime) {
    for (Bullet& bullet : bullets_) {
        if (bullet.isActive()) {
            bullet.move(deltaTime);
        }
    }
}

void Game::removeFinishedBullets() {
    bullets_.erase(std::remove_if(bullets_.begin(), bullets_.end(), [](const Bullet& bullet) {return !bullet.isActive() || bullet.isOutsideWindow(WindowHeight);}), bullets_.end());
}

void Game::resolveBulletHits() {
    for (Bullet& bullet : bullets_) {
        if (!bullet.isActive()) continue;
        if (bullet.isEnemyBullet()) {
            checkEnemyBulletHits(bullet);
        }
        else {
            checkPlayerBulletHits(bullet);
        }
    }
}

void Game::checkPlayerBulletHits(Bullet& bullet) {
    if (hitMysteryShip(bullet)) return;
    if (hitInvader(bullet)) return;
    hitShield(bullet);
}

void Game::checkEnemyBulletHits(Bullet& bullet) {
    if (hitPlayer(bullet)) return;
    hitShield(bullet);
}

sf::FloatRect Game::mysteryShipBounds() const {
    return sf::FloatRect(mysteryShip_.x - MysteryShipWidth / 2.f, MysteryShipTop - MysteryShipDomeRadius, MysteryShipWidth, MysteryShipHeight + MysteryShipDomeRadius);
}

bool Game::hitMysteryShip(Bullet& bullet) {
    if (!mysteryShip_.flying) return false;
    if (!bullet.shape().getGlobalBounds().intersects(mysteryShipBounds())) return false;
    score_ += MysteryShipPoints[std::rand() % 4];
    mysteryShip_.flying = false;
    mysteryShip_.secondsUntilNextFlight = MysteryShipPauseBase + std::rand() % MysteryShipPauseExtra;
    bullet.deactivate();
    return true;
}

bool Game::hitInvader(Bullet& bullet) {
    for (Invader& invader : invaders_.invaders()) {
        if (!invader.isAlive()) continue;
        if (!bullet.shape().getGlobalBounds().intersects(invader.shape().getGlobalBounds())) continue;
        score_ += invader.pointValue();
        invader.destroy();
        bullet.deactivate();
        return true;
    }
    return false;
}

bool Game::hitPlayer(Bullet& bullet) {
    if (player_.isProtectedAfterRespawn()) return false;
    if (!bullet.shape().getGlobalBounds().intersects(player_.shape().getGlobalBounds())) return false;
    bullet.deactivate();
    player_.loseLife();
    return true;
}

bool Game::hitShield(Bullet& bullet) {
    for (ShieldBlock& block : shieldBlocks_) {
        if (!block.intact) continue;
        if (!bullet.shape().getGlobalBounds().intersects(block.shape.getGlobalBounds())) continue;
        block.intact = false;
        bullet.deactivate();
        return true;
    }
    return false;
}

void Game::startNewGame() {
    score_ = 0;
    waveNumber_ = 1;
    gameOver_ = false;
    bullets_.clear();

    player_ = Player(WindowWidth, WindowHeight);
    invaders_ = InvaderGrid();

    buildShields();
    mysteryShip_ = MysteryShip();
    enemyFireCooldown_ = 1.f;
}

void Game::startNextWave() {
    waveNumber_++;
    bullets_.clear();

    invaders_ = InvaderGrid();
    invaders_.setWaveNumber(waveNumber_);

    buildShields();
    mysteryShip_ = MysteryShip();
    enemyFireCooldown_ = 1.f;
}

void Game::endGame() {
    gameOver_ = true;
    bullets_.clear();
}

void Game::buildShields() {
    shieldBlocks_.clear();
    for (float centerX : ShieldCenterPositions) {
        for (int row = 0; row < ShieldRows; ++row) {
            for (int column = 0; column < ShieldColumns; ++column) {
                if (isArchCutout(row, column) || isCornerCutout(row, column)) continue;
                ShieldBlock block;
                block.shape.setSize(sf::Vector2f(ShieldCellSize, ShieldCellSize));
                block.shape.setFillColor(sf::Color::Green);
                block.shape.setPosition(centerX - ShieldColumns * ShieldCellSize / 2.f + column * ShieldCellSize, ShieldTop + row * ShieldCellSize);
                shieldBlocks_.push_back(block);
            }
        }
    }    
}

void Game::drawFrame() {
    window_.clear(sf::Color::Black);
    drawShields();
    drawMysteryShip();
    drawInvaders();
    drawPlayer();
    drawBullets();
    drawHud();
    if (gameOver_) {
        drawGameOverScreen();
    }
    window_.display();
}

void Game::drawShields() {
    for (const ShieldBlock& block : shieldBlocks_) {
        if (block.intact) {
            window_.draw(block.shape);
        }
    }
}

void Game::drawMysteryShip() {
    if (!mysteryShip_.flying) return;
    sf::CircleShape dome(MysteryShipDomeRadius);
    dome.setFillColor(sf::Color::Red);
    dome.setPosition(mysteryShip_.x - MysteryShipDomeRadius, MysteryShipTop - MysteryShipDomeRadius);
    sf::RectangleShape body(sf::Vector2f(MysteryShipWidth, MysteryShipHeight));
    body.setFillColor(sf::Color::Red);
    body.setPosition(mysteryShip_.x - MysteryShipWidth / 2.f, MysteryShipTop);
    window_.draw(dome);
    window_.draw(body);
}

void Game::drawInvaders() {
    for (const Invader& invader : invaders_.invaders()) {
        if (invader.isAlive()) {
            window_.draw(invader.shape());
        }
    }
}

void Game::drawPlayer() {
    if (gameOver_) return;
    bool blinkHidden = player_.isProtectedAfterRespawn() && std::fmod(elapsedTime_ * BlinkFrequency, 2.f) < 1.f;
    if (blinkHidden) return;
    window_.draw(player_.shape());
    sf::RectangleShape turret(sf::Vector2f(TurretWidth, TurretHeight));
    turret.setFillColor(sf::Color::Green);
    turret.setPosition(player_.shape().getPosition().x + Player::Width / 2.f - TurretWidth / 2.f, player_.shape().getPosition().y - TurretHeight);
    window_.draw(turret);
}

void Game::drawBullets() {
    for (const Bullet& bullet : bullets_) {
        if (bullet.isActive()) {
            window_.draw(bullet.shape());
        }
    }
}

void Game::drawHud() {
    drawText("SCORE " + formatScore(score_), 18, 12, 8, sf::Color::White);
    drawText("HI-SCORE " + formatScore(highScore_), 18, WindowWidth / 2, 8, sf::Color::White, true);
    drawText("WAVE " + std::to_string(waveNumber_), 18, WindowWidth - 110, 8, sf::Color::White);
    for (int life = 0; life < player_.lives(); ++life) {
        sf::RectangleShape lifeIcon(sf::Vector2f(LifeIconWidth, LifeIconHeight));
        lifeIcon.setFillColor(sf::Color::Green);
        lifeIcon.setPosition(LifeIconLeft + life * LifeIconSpacing, WindowHeight - LifeIconBottom);
        window_.draw(lifeIcon);
    }
}

void Game::drawGameOverScreen() {
    window_.draw(darkOverlay_);
    drawText("GAME OVER", 44, WindowWidth / 2, 250, sf::Color::White, true);
    drawText("SCORE " + formatScore(score_), 22, WindowWidth / 2, 310, sf::Color::White, true);
    drawText("[R] RESTART   [ESC] EXIT", 18, WindowWidth / 2, 360, sf::Color::Yellow, true);
}

void Game::drawText(const std::string& text, unsigned fontSize, float x, float y, sf::Color color, bool centered) {
    text_.setString(text);
    text_.setCharacterSize(fontSize);
    text_.setFillColor(color);
    sf::FloatRect bounds = text_.getLocalBounds();
    text_.setPosition(centered ? x - bounds.width / 2.f - bounds.left : x, y - bounds.top);
    window_.draw(text_);
}