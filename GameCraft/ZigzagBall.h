#pragma once
#include "BowlingBall.h"

class ZigzagBall : public BowlingBall
{
public:
    int Init() override;

protected:
    void UpdateMovement(float progress) override;
    void Reset() override;

private:
    float m_zigzagAmount{};
    float m_direction{ 1.0f };
};