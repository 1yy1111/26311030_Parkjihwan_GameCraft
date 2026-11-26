#include "InvincibleBuff.h"

namespace
{
    constexpr float INVINCIBLE_BUFF_DURATION{ 5.0f };
}

InvincibleBuff::InvincibleBuff() : Buff{ INVINCIBLE_BUFF_DURATION }
{
}

BuffType InvincibleBuff::GetType() const
{
    return BuffType::Invincible;
}