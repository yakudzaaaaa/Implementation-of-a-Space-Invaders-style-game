#pragma once
#include <SFML/Graphics.hpp>

class Invader {
public:
    static constexpr float Width = 30.f;
    static constexpr float Height = 18.f;

    Invader(float x, float y, int row, int column);
    sf::RectangleShape& shape();
    const sf::RectangleShape& shape() const;
    bool isAlive() const;
    void destroy();
    int row() const;
    int column() const;
    int pointValue() const;

private:
    sf::RectangleShape shape_;
    bool alive_ = true;
    int row_;
    int column_;
};