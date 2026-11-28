#include "Gun.h"

void Gun::Reload()
{
    if (m_ammo < MAX_AMMO)
    {
        ++m_ammo;
    }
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

int Gun::GetMaxAmmo() const
{
    return MAX_AMMO;
}