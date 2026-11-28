#include "ShootEffect.h"
#include <glc2d.h>

namespace
{
    constexpr float EFFECT_DURATION{ 0.12f };
    constexpr float EFFECT_END_Y{ 160.0f };

    constexpr float OUTER_WIDTH{ 16.0f };
    constexpr float INNER_WIDTH{ 4.0f };
}

void ShootEffect::Reset()
{
    m_timer = 0.0f;
    m_posX = 0.0f;
    m_posY = 0.0f;
}

void ShootEffect::Play(float x, float y)
{
    m_timer = EFFECT_DURATION;

    m_posX = x;
    m_posY = y;
}

void ShootEffect::Update(float deltaTime)
{
    if (0.0f >= m_timer)
    {
        return;
    }

    m_timer -= deltaTime;

    if (m_timer < 0.0f)
    {
        m_timer = 0.0f;
    }
}

void ShootEffect::Render(int textureId) const
{
    if (0.0f >= m_timer || 0 > textureId)
    {
        return;
    }

    float height{ m_posY - EFFECT_END_Y };

    if (0.0f >= height)
    {
        return;
    }

    // 남은 시간에 따른 투명도 계산
    float progress{ m_timer / EFFECT_DURATION };

    DWORD outerAlpha{ static_cast<DWORD>(100.0f * progress) };
    DWORD innerAlpha{ static_cast<DWORD>(255.0f * progress) };

    DWORD outerColor{ (outerAlpha << 24) | 0x00FFB800 };
    DWORD innerColor{ (innerAlpha << 24) | 0x00FFF5C0 };

    RECT source{ 0, 0, 1, 1 };

    // 외곽 발광 효과
    VEC2 outerPosition{ m_posX - OUTER_WIDTH / 2.0f, EFFECT_END_Y };
    VEC2 outerScale{ OUTER_WIDTH, height };

    g2_Draw2D(textureId, &source, &outerPosition, &outerScale,
        nullptr, 0.0f, outerColor, true);

    // 중심 발사 궤적
    VEC2 innerPosition{ m_posX - INNER_WIDTH / 2.0f, EFFECT_END_Y };
    VEC2 innerScale{ INNER_WIDTH, height };

    g2_Draw2D(textureId, &source, &innerPosition, &innerScale,
        nullptr, 0.0f, innerColor, true);
}