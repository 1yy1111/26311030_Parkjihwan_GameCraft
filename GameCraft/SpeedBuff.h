#pragma once
#include "Buff.h"

class SpeedBuff : public Buff
{
public:
    SpeedBuff();

    BuffType GetType() const override;
    float GetSpeedMultiplier() const override;
};