#pragma once

class Gun
{
public:
    void Reload();
    void Reset();

    bool Shoot();
    bool CanShoot() const;

    int GetAmmo() const;

private:
    int m_ammo{};
};