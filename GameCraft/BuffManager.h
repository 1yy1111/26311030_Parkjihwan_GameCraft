#pragma once
#include "Buff.h"
#include <vector>
#include <memory>

class BuffManager
{
public:
    void Update(float deltaTime);
    void Clear();

    void AddBuff(std::unique_ptr<Buff> buff);
    void RemoveBuff(BuffType type);

    bool HasBuff(BuffType type) const;

    float GetRemainingTime(BuffType type) const;
    float GetSpeedMultiplier() const;

private:
    std::vector<std::unique_ptr<Buff>> m_buffs;
};