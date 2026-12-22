#include "Invader.h"

const int PointValuesByRow[5] = {30, 20, 20, 10, 10};

Invader::Invader(float x, float y, int row, int column) {
    row_ = row;
    column_ = column;

    shape_.setSize(sf::Vector2f(Width, Height));
    shape_.setFillColor(sf::Color::White);
    shape_.setPosition(x, y);
}

sf::RectangleShape& Invader::shape() {
    return shape_;
}

const sf::RectangleShape& Invader::shape() const {
    return shape_;
}

bool Invader::isAlive() const {
    return alive_;
}

void Invader::destroy() {
    alive_ = false;
}

int Invader::row() const {
    return row_;
}

int Invader::column() const {
    return column_;
}

int Invader::pointValue() const {
    return PointValuesByRow[row_];
}