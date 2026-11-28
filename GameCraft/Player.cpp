#include "Player.h"
#include "App.h"
#include "GameInput.h"
#include <glc2d.h>
#include <algorithm>
#include <cmath>

namespace
{
    constexpr float PLAYER_MIN_X{ -15.0f };
    constexpr float PLAYER_MAX_X{ 870.0f };
    constexpr float PLAYER_Y{ 450.0f };
}

int Player::Init()
{
    m_txPlayer = g2_TextureLoad("resource/Texture/Player/pin.png", 0);
    m_txPlayerGun = g2_TextureLoad("resource/Texture/Player/pin_gun.png", 0);

    if (0 > m_txPlayer || 0 > m_txPlayerGun)
    {
        return -1;
    }

    m_scale = 0.7f;

    float playerWidth{ g2_TextureWidth(m_txPlayer) * m_scale };

    m_posX = (g2_GetScnW() - playerWidth) / 2.0f;
    m_posY = PLAYER_Y;

    m_buffManager.Clear();
    m_gun.Reset();

    return 0;
}

void Player::Destroy()
{
    m_buffManager.Clear();
    m_gun.Reset();

    if (0 <= m_txPlayer)
    {
        g2_TextureRelease(m_txPlayer);
        m_txPlayer = -1;
    }

    if (0 <= m_txPlayerGun)
    {
        g2_TextureRelease(m_txPlayerGun);
        m_txPlayerGun = -1;
    }
}

int Player::Update()
{
    float deltaTime{ g_pApp->GetDeltaTime() / 1000.0f };

    m_buffManager.Update(deltaTime);

    float speedMultiplier = m_buffManager.GetSpeedMultiplier();

    if (GetGameInput()->IsMoveLeft())
    {
        m_buffManager.RemoveBuff(BuffType::Invincible);

        Move(-1.0f, deltaTime * speedMultiplier);
    }

    if (GetGameInput()->IsMoveRight())
    {
        m_buffManager.RemoveBuff(BuffType::Invincible);

        Move(1.0f, deltaTime * speedMultiplier);
    }

    m_posX = std::clamp(m_posX, PLAYER_MIN_X, PLAYER_MAX_X);

    return 0;
}

int Player::Render()
{
    VEC2 position{ m_posX, m_posY };
    VEC2 scale{ m_scale, m_scale };

    DWORD color{ 0xFFFFFFFF };

    if (m_buffManager.HasBuff(BuffType::Invincible))
    {
        float remainingTime = m_buffManager.GetRemainingTime(BuffType::Invincible);

        float pulse{ (std::sin(remainingTime * 8.0f) + 1.0f) / 2.0f };

        DWORD green{ static_cast<DWORD>(180.0f + 65.0f * pulse) };
        DWORD blue{ static_cast<DWORD>(40.0f + 100.0f * pulse) };

        color = 0xFFFF0000 | (green << 8) | blue;
    }

    int texture{ m_gun.CanShoot() ? m_txPlayerGun : m_txPlayer };

    g2_Draw2D(texture, nullptr, &position, &scale,
        nullptr, 0.0f, color);

    return 0;
}

BuffManager& Player::GetBuffManager()
{
    return m_buffManager;
}

const BuffManager& Player::GetBuffManager() const
{
    return m_buffManager;
}

Gun& Player::GetGun()
{
    return m_gun;
}

const Gun& Player::GetGun() const
{
    return m_gun;
}