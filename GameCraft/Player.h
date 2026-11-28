#pragma once
#include "Character.h"
#include "BuffManager.h"
#include "Gun.h"

class Player : public Character
{
public:
    int Init() override;
    void Destroy() override;
    int Update() override;
    int Render() override;

    BuffManager& GetBuffManager();
    const BuffManager& GetBuffManager() const;

    Gun& GetGun();
    const Gun& GetGun() const;

private:
    int m_txPlayer{ -1 };
    int m_txPlayerGun{ -1 };

    BuffManager m_buffManager{};
    Gun m_gun{};
};