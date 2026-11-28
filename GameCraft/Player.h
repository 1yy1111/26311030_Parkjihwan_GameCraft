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

    void ObtainInvincibleItem();
    bool UseInvincibleItem();
    bool HasInvincibleItem() const;

    float GetCenterX() const;

    void StartHit(float ballX);
    void UpdateHit(float deltaTime);

private:
    int m_txPlayerGun{ -1 };

    BuffManager m_buffManager{};
    Gun m_gun{};

    bool m_hasInvincibleItem{};

    float m_hitTimer{};
    float m_hitDirection{ 1.0f };
    float m_rotationAngle{};
};