#pragma once
#include <SFML/Graphics.hpp>

class Bullet {
public:
    static constexpr float Width = 3.f;
    static constexpr float Length = 12.f;

    Bullet(float centerX, float topY, float verticalSpeed, bool firedByEnemy);
    void move(float deltaTime);
    bool isOutsideWindow(float windowHeight) const;
    bool isActive() const;
    void deactivate();
    bool isEnemyBullet() const;
    const sf::RectangleShape& shape() const;

private:
    sf::RectangleShape shape_;
    float verticalSpeed_;
    bool active_ = true;
    bool firedByEnemy_;
};