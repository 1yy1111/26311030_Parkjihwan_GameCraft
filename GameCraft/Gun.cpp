#include "Gun.h"

namespace
{
    constexpr int MAX_AMMO{ 1 };
}

void Gun::Reload()
{
    m_ammo = MAX_AMMO;
}

void Gun::Reset()
{
    m_ammo = 0;
}

bool Gun::Shoot()
{
    if (!CanShoot())
    {
        return false;
    }

    --m_ammo;

    return true;
}

bool Gun::CanShoot() const
{
    return 0 < m_ammo;
}

int Gun::GetAmmo() const
{
    return m_ammo;
}