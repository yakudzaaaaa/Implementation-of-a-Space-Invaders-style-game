#pragma once
#include "Invader.h"
#include <vector>

class InvaderGrid {
public:
    static constexpr int RowCount = 5;
    static constexpr int ColumnCount = 11;
    static constexpr int TotalCount = RowCount * ColumnCount;

    InvaderGrid();

    void setWaveNumber(int wave);
    void move(float deltaTime, float windowWidth);
    bool hasReachedPlayerLine(float playerTopY) const;
    bool isCleared() const;
    int aliveCount() const;

    int randomBottomInvaderIndex();

    std::vector<Invader>& invaders();
    const std::vector<Invader>& invaders() const;

private:
    bool willTouchSide(float step, float windowWidth) const;

    std::vector<Invader> invaders_;
    float horizontalDirection_ = 1.f;
    int waveNumber_ = 1;
};