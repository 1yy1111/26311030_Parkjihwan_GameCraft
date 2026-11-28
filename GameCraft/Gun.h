#pragma once

class Gun
{
public:
    void Reload();
    void Reset();

    bool Shoot();
    bool CanShoot() const;

    int GetAmmo() const;
    int GetMaxAmmo() const;

private:
    static constexpr int MAX_AMMO{ 3 };

    int m_ammo{};
};