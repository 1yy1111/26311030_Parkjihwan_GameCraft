#pragma once
#include "BowlingBall.h"

class BounceBall : public BowlingBall
{
public:
    int Init() override;
    int Render() override;

protected:
    void UpdateMovement(float progress) override;
    void Reset() override;

private:
    void RenderShadow();

private:
    float m_targetX{};
    float m_bounceCount{};
};