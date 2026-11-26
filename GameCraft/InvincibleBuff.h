#pragma once
#include "Buff.h"

class InvincibleBuff : public Buff
{
public:
    InvincibleBuff();

    BuffType GetType() const override;
};