#include "SpeedBuff.h"

namespace
{
    constexpr float SPEED_BUFF_DURATION{ 5.0f };
    constexpr float SPEED_BUFF_MULTIPLIER{ 1.5f };
}

SpeedBuff::SpeedBuff() : Buff{ SPEED_BUFF_DURATION }
{
}

BuffType SpeedBuff::GetType() const
{
    return BuffType::Speed;
}

float SpeedBuff::GetSpeedMultiplier() const
{
    return SPEED_BUFF_MULTIPLIER;
}