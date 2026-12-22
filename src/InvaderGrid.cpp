#include "InvaderGrid.h"
#include <cstdlib>
#include <algorithm>

const float BaseSpeed = 30.f;
const float SpeedPerWave = 6.f;
const float SpeedPerLostInvader = 1.2f;
const float StepDownDistance = 18.f;
const float SideMargin = 16.f;

InvaderGrid::InvaderGrid() {
    const float left = 50.f;
    const float top = 60.f;
    const float horizontalSpacing = 50.f;
    const float verticalSpacing = 34.f;

    for (int row = 0; row < RowCount; ++row) {
        for (int column = 0; column < ColumnCount; ++column) {
            invaders_.emplace_back(left + column * horizontalSpacing, top + row * verticalSpacing, row, column);
        }
    }
}

void InvaderGrid::setWaveNumber(int wave) {
    waveNumber_ = wave;
}

void InvaderGrid::move(float deltaTime, float windowWidth) {
    int alive = aliveCount();
    if (alive == 0) return;
    float speed = BaseSpeed + waveNumber_ * SpeedPerWave + (TotalCount - alive) * SpeedPerLostInvader;
    float step = speed * horizontalDirection_ * deltaTime;
    if (willTouchSide(step, windowWidth)) {
        horizontalDirection_ = -horizontalDirection_;
        for (Invader& invader : invaders_) {
            if (invader.isAlive()) {
                invader.shape().move(0.f, StepDownDistance);
            }
        }
    } else {
        for (Invader& invader : invaders_) {
            if (invader.isAlive()) {
                invader.shape().move(step, 0.f);
            }
        }
    }
}

bool InvaderGrid::willTouchSide(float step, float windowWidth) const {
    for (const Invader& invader : invaders_) {
        if (!invader.isAlive()) continue;
        float left = invader.shape().getPosition().x + step;
        float right = left + Invader::Width;
        if (left < SideMargin || right > windowWidth - SideMargin) return true;
    }
    return false;
}

bool InvaderGrid::hasReachedPlayerLine(float playerTopY) const {
    for (const Invader& invader : invaders_)
        if (invader.isAlive() && invader.shape().getPosition().y + Invader::Height >= playerTopY) return true;
    return false;
}

bool InvaderGrid::isCleared() const {
    return std::none_of(invaders_.begin(), invaders_.end(), [](const Invader& invader) { return invader.isAlive(); });
}

int InvaderGrid::aliveCount() const {
    return static_cast<int>::count_if(invaders_.begin(), invaders_.end(), [](const Invader& invader) { return invader.isAlive(); });    
}

int InvaderGrid::randomBottomInvaderIndex() {
    std::vector<int> bottomOfColumn(ColumnCount, -1);

    for (int i = 0; i < invaders_.size(); ++i) {
        Invader& invader = invaders_[i];

        if (!invader.isAlive()) continue;

        int column = invader.column();
        int currentIndex = bottomOfColumn[column];

        if (currentIndex == -1 || invader.shape().getPosition().y > invaders_[currentIndex].shape().getPosition().y) {
            bottomOfColumn[column] = i;
        }
    }

    std::vector<int> shooters;

    for (int index : bottomOfColumn) {
        if (index != -1) {
            shooters.push_back(index);
        }
    }

    if (shooters.empty()) return -1;

    return shooters[std::rand() % shooters.size()];
}

std::vector<Invader>& InvaderGrid::invaders() {
    return invaders_;
}

const std::vector<Invader>& InvaderGrid::invaders() const {
    return invaders_;
}