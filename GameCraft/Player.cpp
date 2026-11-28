#include "Player.h"
#include "App.h"
#include "GameInput.h"
#include "InvincibleBuff.h"
#include <glc2d.h>
#include <algorithm>
#include <cmath>
#include <memory>

namespace
{
    constexpr float PLAYER_LANE_MARGIN{ 110.0f };
    constexpr float PLAYER_Y{ 450.0f };

    // 피격 애니메이션
    constexpr float HIT_DURATION{ 0.5f };
    constexpr float HIT_MAX_ANGLE{ 1.57079632f };
    constexpr float HIT_PIVOT_Y{ 590.0f };
}

int Player::Init()
{
    const TextureManager& textureManager = g_pApp->GetResourceManager().GetTextureManager();

    m_txPlayerGun = textureManager.Get(TextureType::PlayerGun);

    if (0 > m_txPlayerGun)
    {
        return -1;
    }

    m_scale = 0.7f;

    float playerWidth{ g2_TextureWidth(m_txPlayerGun) * m_scale };

    m_posX = (g2_GetScnW() - playerWidth) / 2.0f;
    m_posY = PLAYER_Y;

    m_buffManager.Clear();
    m_gun.Reset();

    m_hasInvincibleItem = false;

    // 피격 상태 초기화
    m_hitTimer = 0.0f;
    m_hitDirection = 1.0f;
    m_rotationAngle = 0.0f;

    return 0;
}

void Player::Destroy()
{
    m_buffManager.Clear();
    m_gun.Reset();

    m_hasInvincibleItem = false;

    m_hitTimer = 0.0f;
    m_hitDirection = 1.0f;
    m_rotationAngle = 0.0f;

    m_txPlayerGun = -1;
}

int Player::Update()
{
    float deltaTime{ g_pApp->GetDeltaTime() / 1000.0f };

    m_buffManager.Update(deltaTime);

    float speedMultiplier = m_buffManager.GetSpeedMultiplier();

    bool isMoveLeft = GetGameInput()->IsMoveLeft();
    bool isMoveRight = GetGameInput()->IsMoveRight();

    // 이동하면 무적 효과 해제
    if (isMoveLeft || isMoveRight)
    {
        m_buffManager.RemoveBuff(BuffType::Invincible);
    }

    if (isMoveLeft)
    {
        Move(-1.0f, deltaTime * speedMultiplier);
    }

    if (isMoveRight)
    {
        Move(1.0f, deltaTime * speedMultiplier);
    }

    // 플레이어 이동 범위 제한
    float playerWidth{ g2_TextureWidth(m_txPlayerGun) * m_scale };
    float halfWidth{ playerWidth / 2.0f };

    float minX{ PLAYER_LANE_MARGIN - halfWidth };
    float maxX{ g2_GetScnW() - PLAYER_LANE_MARGIN - halfWidth };

    m_posX = std::clamp(m_posX, minX, maxX);

    // 정지 상태에서 무적 아이템 사용
    if (!isMoveLeft && !isMoveRight &&
        GetGameInput()->IsInteractPressed())
    {
        UseInvincibleItem();
    }

    return 0;
}

int Player::Render()
{
    VEC2 position{ m_posX, m_posY };
    VEC2 scale{ m_scale, m_scale };

    DWORD color{ 0xFFFFFFFF };

    // 무적 상태 황금빛 효과
    if (m_buffManager.HasBuff(BuffType::Invincible))
    {
        float remainingTime = m_buffManager.GetRemainingTime(BuffType::Invincible);

        float pulse{ (std::sin(remainingTime * 8.0f) + 1.0f) / 2.0f };

        DWORD green{ static_cast<DWORD>(180.0f + 65.0f * pulse) };
        DWORD blue{ static_cast<DWORD>(40.0f + 100.0f * pulse) };

        color = 0xFFFF0000 | (green << 8) | blue;
    }

    // 피격 시 볼링핀 하단을 중심으로 회전
    if (0.0f != m_rotationAngle)
    {
        float screenScale = g2_GetScnScale();

        VEC2 rotationCenter
        {
            GetCenterX() * screenScale,
            HIT_PIVOT_Y * screenScale
        };

        g2_Draw2D(m_txPlayerGun, nullptr, &position, &scale,
            &rotationCenter, m_rotationAngle, color);
    }
    else
    {
        g2_Draw2D(m_txPlayerGun, nullptr, &position, &scale,
            nullptr, 0.0f, color);
    }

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

void Player::ObtainInvincibleItem()
{
    m_hasInvincibleItem = true;
}

bool Player::UseInvincibleItem()
{
    if (!m_hasInvincibleItem)
    {
        return false;
    }

    if (m_buffManager.HasBuff(BuffType::Invincible))
    {
        return false;
    }

    m_buffManager.AddBuff(std::make_unique<InvincibleBuff>());

    m_hasInvincibleItem = false;

    return true;
}

bool Player::HasInvincibleItem() const
{
    return m_hasInvincibleItem;
}

float Player::GetCenterX() const
{
    float playerWidth{ g2_TextureWidth(m_txPlayerGun) * m_scale };

    return m_posX + playerWidth / 2.0f;
}

void Player::StartHit(float ballX)
{
    m_hitTimer = 0.0f;
    m_rotationAngle = 0.0f;

    m_hitDirection = ballX < GetCenterX() ? -1.0f : 1.0f;
}

void Player::UpdateHit(float deltaTime)
{
    m_hitTimer += deltaTime;

    float progress{ m_hitTimer / HIT_DURATION };

    progress = std::clamp(progress, 0.0f, 1.0f);

    m_rotationAngle = HIT_MAX_ANGLE * progress * progress * m_hitDirection;
}