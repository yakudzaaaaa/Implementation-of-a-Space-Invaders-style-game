#include "Player.h"
#include <algorithm>

const float MovementSpeed = 300.f;
const float BottomOffset = 46.f;
const float SideMargin = 4.f;
const float RespawnProtectionSeconds = 1.5f;
const float PlayerBulletSpeed = 500.f;

Player::Player(float windowWidth, float windowHeight) {
    windowWidth_ = windowWidth;
    windowHeight_ = windowHeight;

    shape_.setSize(sf::Vector2f(Width, Height));
    shape_.setFillColor(sf::Color::Green);
    respawnAtCenter();
}

void Player::startMovingLeft() {
    movingLeft_ = true;
}

void Player::stopMovingLeft() {
    movingLeft_ = false;
}

void Player::startMovingRight() {
    movingRight_ = true;
}

void Player::stopMovingRight() {
    movingRight_ = false;
}    

void Player::fire(std::vector<Bullet>& bullets) {
    if (hasActiveBullet(bullets)) return;
    float centerX = shape_.getPosition().x + Width / 2.f;
    float topY = shape_.getPosition().y;
    bullets.emplace_back(centerX, topY - Bullet::Length, -PlayerBulletSpeed, false);
}

bool Player::hasActiveBullet(const std::vector<Bullet>& bullets) const {
    for (const Bullet& bullet : bullets) {
        if (bullet.isActive() && !bullet.isEnemyBullet()) return true;
    }
    return false;
}

void Player::move(float deltaTime) {
    if (respawnProtection_ > 0.f) {
        respawnProtection_ -= deltaTime;
    }
    float direction = (movingRight_ ? 1.f : 0.f) - (movingLeft_ ? 1.f : 0.f);
    shape_.move(direction * MovementSpeed * deltaTime, 0.f);
    float leftLimit = SideMargin;
    float rightLimit = windowWidth_ - SideMargin - Width;
    float clampedX = std::clamp(shape_.getPosition().x, leftLimit, rightLimit);
    shape_.setPosition(clampedX, shape_.getPosition().y);
}

void Player::loseLife() {
    lives_--;
    respawnProtection_ = RespawnProtectionSeconds;
    respawnAtCenter();
}

void Player::respawnAtCenter() {
    shape_.setPosition(windowWidth_ / 2.f - Width / 2.f, windowHeight_ - BottomOffset);
}

bool Player::isProtectedAfterRespawn() const {
    return respawnProtection_ > 0.f;
}

int Player::lives() const {
    return lives_;
}

const sf::RectangleShape& Player::shape() const {
    return shape_;
}