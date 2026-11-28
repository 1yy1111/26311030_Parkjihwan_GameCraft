#include "GameHUD.h"
#include "Player.h"
#include "TextureManager.h"
#include "FontManager.h"
#include <glc2d.h>

int GameHUD::Init(const TextureManager& textureManager, const FontManager& fontManager)
{
    m_scoreFont = fontManager.Get(FontType::Score);

    m_txSpeedItem = textureManager.Get(TextureType::SpeedItem);
    m_txInvincibleItem = textureManager.Get(TextureType::InvincibleItem);
    m_txAmmoItem = textureManager.Get(TextureType::AmmoItem);

    if (0 > m_scoreFont ||
        0 > m_txSpeedItem ||
        0 > m_txInvincibleItem ||
        0 > m_txAmmoItem)
    {
        return -1;
    }

    return 0;
}

void GameHUD::Destroy()
{
    m_scoreFont = -1;

    m_txSpeedItem = -1;
    m_txInvincibleItem = -1;
    m_txAmmoItem = -1;
}

void GameHUD::Render(int score, const Player& player) const
{
    RenderScore(score);
    RenderSpeed(player);
    RenderInvincible(player);
    RenderAmmo(player);
}

void GameHUD::RenderScore(int score) const
{
    g2_FontDrawText(m_scoreFont, { 25, 20 }, 0xFFFFE7B0,
        "SCORE %03d", score);
}

void GameHUD::RenderSpeed(const Player& player) const
{
    const BuffManager& buffManager = player.GetBuffManager();

    if (!buffManager.HasBuff(BuffType::Speed))
    {
        return;
    }

    VEC2 itemPos{ 925.0f, 20.0f };
    VEC2 itemScale{ 0.5f, 0.5f };

    g2_Draw2D(m_txSpeedItem, nullptr, &itemPos, &itemScale);

    float remainingTime = buffManager.GetRemainingTime(BuffType::Speed);

    g2_FontDrawText(m_scoreFont, { 925, 90 }, 0xFFFFFFFF,
        "%.1fs", remainingTime);
}

void GameHUD::RenderInvincible(const Player& player) const
{
    const BuffManager& buffManager = player.GetBuffManager();

    bool isInvincible = buffManager.HasBuff(BuffType::Invincible);
    bool hasInvincibleItem = player.HasInvincibleItem();

    if (!isInvincible && !hasInvincibleItem)
    {
        return;
    }

    VEC2 itemPos{ 835.0f, 20.0f };
    VEC2 itemScale{ 0.5f, 0.5f };

    g2_Draw2D(m_txInvincibleItem, nullptr, &itemPos, &itemScale);

    if (isInvincible)
    {
        float remainingTime = buffManager.GetRemainingTime(BuffType::Invincible);

        g2_FontDrawText(m_scoreFont, { 835, 90 }, 0xFFFFD700,
            "%.1fs", remainingTime);

        if (hasInvincibleItem)
        {
            g2_FontDrawText(m_scoreFont, { 835, 115 }, 0xFFFFFFFF,
                "READY +1");
        }
    }
    else
    {
        g2_FontDrawText(m_scoreFont, { 835, 90 }, 0xFFFFFFFF,
            "READY");
    }
}

void GameHUD::RenderAmmo(const Player& player) const
{
    const Gun& gun = player.GetGun();

    VEC2 itemPos{ 745.0f, 20.0f };
    VEC2 itemScale{ 0.5f, 0.5f };

    g2_Draw2D(m_txAmmoItem, nullptr, &itemPos, &itemScale);

    DWORD color{ gun.CanShoot() ? 0xFFFFFFFF : 0xFFAAAAAA };

    g2_FontDrawText(m_scoreFont, { 745, 90 }, color,
        "%d / %d", gun.GetAmmo(), gun.GetMaxAmmo());
}