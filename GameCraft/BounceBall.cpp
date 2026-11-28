#include "BounceBall.h"
#include "App.h"
#include <glc2d.h>
#include <random>
#include <cmath>

namespace
{
    constexpr float PI{ 3.14159265f };

    // 좌우 이동 범위
    constexpr float BALL_MIN_X{ 100.0f };
    constexpr float BALL_MAX_X{ 924.0f };

    // 바운스 높이
    constexpr float MIN_BOUNCE_HEIGHT{ 5.0f };
    constexpr float MAX_BOUNCE_HEIGHT{ 120.0f };

    // 바운스 이동량
    constexpr float MIN_BOUNCE_COUNT{ 2.5f };
    constexpr float MAX_BOUNCE_COUNT{ 4.5f };

    std::mt19937 randomEngine{ std::random_device{}() };
}

int BounceBall::Init()
{
    m_speed = 288.0f;
    m_sizeMultiplier = 0.6f;

    if (0 > BowlingBall::Init())
    {
        return -1;
    }

    Reset();

    return 0;
}

void BounceBall::Reset()
{
    BowlingBall::Reset();

    std::uniform_real_distribution<float> randomX
    {
        BALL_MIN_X, BALL_MAX_X
    };

    std::uniform_real_distribution<float> randomBounceCount
    {
        MIN_BOUNCE_COUNT, MAX_BOUNCE_COUNT
    };

    m_targetX = randomX(randomEngine);
    m_bounceCount = randomBounceCount(randomEngine);
}

void BounceBall::UpdateMovement(float progress)
{
    // 직선 이동
    float startX{ g2_GetScnW() / 2.0f };

    m_posX = startX + (m_targetX - startX) * progress;

    // 원근감에 따른 최대 바운스 높이
    float maxHeight
    {
        MIN_BOUNCE_HEIGHT +
        (MAX_BOUNCE_HEIGHT - MIN_BOUNCE_HEIGHT) * progress
    };

    // 바운스 높이 계산
    float bounce = std::fabs(std::sin(progress * PI * m_bounceCount));

    m_bounceHeight = bounce * maxHeight;
}

int BounceBall::Render()
{
    if (IsDestroyed())
    {
        return 0;
    }

    if (IsRolling())
    {
        RenderShadow();
    }

    return BowlingBall::Render();
}

void BounceBall::RenderShadow()
{
    const TextureManager& textureManager = g_pApp->GetResourceManager().GetTextureManager();

    int texture = textureManager.Get(TextureType::BounceBallRoll);

    if (0 > texture)
    {
        return;
    }

    RECT source{ 0, 0, 256, 256 };

    VEC2 scale
    {
        m_scale * 0.85f,
        m_scale * 0.18f
    };

    VEC2 position
    {
        m_posX - 256.0f * scale.x / 2.0f,
        m_posY + 256.0f * m_scale / 2.0f
               - 256.0f * scale.y / 2.0f
    };

    g2_Draw2D(texture, &source, &position, &scale,
        nullptr, 0.0f, 0x50000000, true);
}