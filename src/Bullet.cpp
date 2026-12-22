#include "Bullet.h"

const float OffScreenMargin = 20.f;

Bullet::Bullet(float centerX, float topY, float verticalSpeed, bool firedByEnemy) {
    verticalSpeed_ = verticalSpeed;
    firedByEnemy_ = firedByEnemy;

    shape_.setSize(sf::Vector2f(Width, Length));
    shape_.setFillColor(sf::Color::White);
    shape_.setPosition(centerX - Width / 2.f, topY);
}

void Bullet::move(float deltaTime) {
    shape_.move(0.f, verticalSpeed_ * deltaTime);
}

bool Bullet::isOutsideWindow(float windowHeight) const {
    float y = shape_.getPosition().y;
    return y < -OffScreenMargin || y > windowHeight + OffScreenMargin;
}

bool Bullet::isActive() const {
    return active_;
}

void Bullet::deactivate() {
    active_ = false;
}

bool Bullet::isEnemyBullet() const {
    return firedByEnemy_;
}

const sf::RectangleShape& Bullet::shape() const {
    return shape_;
}