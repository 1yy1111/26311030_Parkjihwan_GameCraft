#include "BuffManager.h"
#include <algorithm>
#include <utility>

void BuffManager::Update(float deltaTime)
{
    for (auto& buff : m_buffs)
    {
        buff->Update(deltaTime);
    }

    m_buffs.erase(
        std::remove_if(
            m_buffs.begin(),
            m_buffs.end(),
            [](const std::unique_ptr<Buff>& buff)
            {
                return buff->IsExpired();
            }
        ),
        m_buffs.end()
    );
}

void BuffManager::Clear()
{
    m_buffs.clear();
}

void BuffManager::AddBuff(std::unique_ptr<Buff> buff)
{
    if (!buff)
    {
        return;
    }

    for (auto& activeBuff : m_buffs)
    {
        if (activeBuff->GetType() == buff->GetType())
        {
            activeBuff->Reset();
            return;
        }
    }

    m_buffs.push_back(std::move(buff));
}

void BuffManager::RemoveBuff(BuffType type)
{
    m_buffs.erase(
        std::remove_if(
            m_buffs.begin(),
            m_buffs.end(),
            [type](const std::unique_ptr<Buff>& buff)
            {
                return type == buff->GetType();
            }
        ),
        m_buffs.end()
    );
}

bool BuffManager::HasBuff(BuffType type) const
{
    for (const auto& buff : m_buffs)
    {
        if (type == buff->GetType())
        {
            return true;
        }
    }

    return false;
}

float BuffManager::GetRemainingTime(BuffType type) const
{
    for (const auto& buff : m_buffs)
    {
        if (type == buff->GetType())
        {
            return buff->GetRemainingTime();
        }
    }

    return 0.0f;
}

float BuffManager::GetSpeedMultiplier() const
{
    float multiplier{ 1.0f };

    for (const auto& buff : m_buffs)
    {
        multiplier *= buff->GetSpeedMultiplier();
    }

    return multiplier;
}