#include "ZigzagBall.h"
#include <glc2d.h>
#include <random>
#include <cmath>
#include <algorithm>

namespace
{
    // 레인 좌우 이동 범위
    constexpr float LANE_MIN_HALF_WIDTH{ 62.0f };
    constexpr float LANE_MAX_HALF_WIDTH{ 442.0f };

    // 볼링공 반지름
    constexpr float BALL_RADIUS{ 100.0f };

    // 지그재그 이동량
    constexpr float ZIGZAG_MIN_AMOUNT{ 1.5f };
    constexpr float ZIGZAG_MAX_AMOUNT{ 3.5f };

    std::mt19937 randomEngine{ std::random_device{}() };
}

int ZigzagBall::Init()
{
    m_speed = 204.0f;
    m_sizeMultiplier = 0.7f;

    if (0 > BowlingBall::Init())
    {
        return -1;
    }

    Reset();

    return 0;
}

void ZigzagBall::Reset()
{
    BowlingBall::Reset();

    std::uniform_real_distribution<float> randomAmount
    {
        ZIGZAG_MIN_AMOUNT,
        ZIGZAG_MAX_AMOUNT
    };

    std::uniform_int_distribution<int> randomDirection{ 0, 1 };

    m_zigzagAmount = randomAmount(randomEngine);

    m_direction = 0 == randomDirection(randomEngine)
        ? -1.0f : 1.0f;
}

void ZigzagBall::UpdateMovement(float progress)
{
    float centerX{ g2_GetScnW() / 2.0f };

    // 원근감에 따른 레인 너비
    float halfWidth
    {
        LANE_MIN_HALF_WIDTH +
        (LANE_MAX_HALF_WIDTH - LANE_MIN_HALF_WIDTH) * progress
    };

    // 공 크기를 고려한 이동 가능 범위
    float radius{ BALL_RADIUS * m_scale };

    halfWidth = (std::max)(0.0f, halfWidth - radius);

    // 0~2 사이에서 반복되는 이동 값
    float phase = std::fmod(0.5f + progress * m_zigzagAmount, 2.0f);

    // 삼각파 계산 (-1 ~ 1)
    float zigzag
    {
        phase <= 1.0f
        ? phase * 2.0f - 1.0f
        : (2.0f - phase) * 2.0f - 1.0f
    };

    m_posX = centerX + zigzag * halfWidth * m_direction;
}