#include "Buff.h"
#include <algorithm>

Buff::Buff(float duration)
    : m_duration{ duration }, m_remainingTime{ duration }
{
}

float Buff::GetSpeedMultiplier() const
{
    return 1.0f;
}

void Buff::Update(float deltaTime)
{
    m_remainingTime -= deltaTime;
    m_remainingTime = std::max(0.0f, m_remainingTime);
}

void Buff::Reset()
{
    m_remainingTime = m_duration;
}

bool Buff::IsExpired() const
{
    return m_remainingTime <= 0.0f;
}

float Buff::GetRemainingTime() const
{
    return m_remainingTime;
}