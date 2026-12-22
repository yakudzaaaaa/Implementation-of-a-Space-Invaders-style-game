#pragma once
#include <SFML/Graphics.hpp>
#include "Bullet.h"
#include <vector>

class Player {
public:
    static constexpr float Width = 46.f;
    static constexpr float Height = 16.f;

    Player() = default;
    Player(float windowWidth, float windowHeight);
    void startMovingLeft();
    void stopMovingLeft();
    void startMovingRight();
    void stopMovingRight();
    void fire(std::vector<Bullet>& bullets);
    void move(float deltaTime);
    void loseLife();
    bool isProtectedAfterRespawn() const;
    int lives() const;
    const sf::RectangleShape& shape() const;

private:
    bool hasActiveBullet(const std::vector<Bullet>& bullets) const;
    void respawnAtCenter();

    sf::RectangleShape shape_;
    bool movingLeft_ = false;
    bool movingRight_ = false;
    float windowWidth_ = 0.f;
    float windowHeight_ = 0.f;
    int lives_ = 3;
    float respawnProtection_ = 0.f;
};