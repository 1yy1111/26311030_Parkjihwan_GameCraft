#include "GameHUD.h"
#include "Player.h"
#include "TextureManager.h"
#include "FontManager.h"

#include <algorithm>
#include <cmath>

namespace
{
    // 점수 패널
    constexpr float SCORE_X{ 20.0f };
    constexpr float SCORE_Y{ 15.0f };
    constexpr float SCORE_SCALE{ 0.9f };

    // 아이템 슬롯
    constexpr float SLOT_Y{ 15.0f };
    constexpr float SLOT_SCALE{ 0.9f };
    constexpr float SLOT_SIZE{ 99.0f };

    constexpr float SPEED_X{ 675.0f };
    constexpr float INVINCIBLE_X{ 790.0f };
    constexpr float AMMO_X{ 905.0f };

    // 아이템 아이콘
    constexpr float ICON_SCALE{ 0.6f };
    constexpr float AMMO_SCALE{ 0.55f };

    // 게이지
    constexpr float GAUGE_Y{ 120.0f };
    constexpr float GAUGE_HEIGHT{ 6.0f };

    // 버프 최대 지속시간
    constexpr float SPEED_DURATION{ 5.0f };
    constexpr float INVINCIBLE_DURATION{ 5.0f };

    // 색상
    constexpr DWORD ACTIVE_COLOR{ 0xFFFFFFFF };
    constexpr DWORD INACTIVE_COLOR{ 0xFF505050 };

    constexpr DWORD SCORE_COLOR{ 0xFFFFE7B0 };
    constexpr DWORD TEXT_COLOR{ 0xFFFFFFFF };

    constexpr DWORD SPEED_GAUGE_COLOR{ 0xFF32BFF4 };
    constexpr DWORD INVINCIBLE_GAUGE_COLOR{ 0xFFFFC340 };
    constexpr DWORD GAUGE_BG_COLOR{ 0xFF172437 };
}

int GameHUD::Init(const TextureManager& textureManager, const FontManager& fontManager)
{
    // 폰트
    m_scoreFont = fontManager.Get(FontType::Score);
    m_numberFont = fontManager.Get(FontType::Normal);

    // HUD 텍스처
    m_txScorePanel = textureManager.Get(TextureType::HudScorePanel);
    m_txItemSlot = textureManager.Get(TextureType::HudItemSlot);

    // 아이템 텍스처
    m_txSpeedItem = textureManager.Get(TextureType::SpeedItem);
    m_txInvincibleItem = textureManager.Get(TextureType::InvincibleItem);
    m_txAmmoItem = textureManager.Get(TextureType::AmmoItem);

    if (0 > m_scoreFont ||
        0 > m_numberFont ||
        0 > m_txScorePanel ||
        0 > m_txItemSlot ||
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
    m_numberFont = -1;

    m_txScorePanel = -1;
    m_txItemSlot = -1;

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
    // 점수 패널
    VEC2 position{ SCORE_X, SCORE_Y };
    VEC2 scale{ SCORE_SCALE, SCORE_SCALE };

    g2_Draw2D(m_txScorePanel, nullptr, &position, &scale);

    // SCORE 문구
    g2_FontDrawText(m_scoreFont, { 74, 28 }, TEXT_COLOR,
        "SCORE");

    // 점수 출력
    g2_FontDrawText(m_numberFont, { 80, 57 }, SCORE_COLOR,
        "%03d", score);
}

void GameHUD::RenderSpeed(const Player& player) const
{
    const BuffManager& buffManager = player.GetBuffManager();

    bool isActive = buffManager.HasBuff(BuffType::Speed);

    // 슬롯
    RenderSlot(SPEED_X, SLOT_Y);

    // 아이콘 중앙 배치
    RenderIcon(
        m_txSpeedItem,
        SPEED_X + SLOT_SIZE / 2.0f,
        SLOT_Y + SLOT_SIZE / 2.0f,
        ICON_SCALE,
        isActive
    );

    // 남은 지속시간
    float ratio{};

    if (isActive)
    {
        float remainingTime = buffManager.GetRemainingTime(BuffType::Speed);

        ratio = remainingTime / SPEED_DURATION;
    }

    RenderGauge(SPEED_X, GAUGE_Y, ratio, SPEED_GAUGE_COLOR);
}

void GameHUD::RenderInvincible(const Player& player) const
{
    const BuffManager& buffManager = player.GetBuffManager();

    bool isActive = buffManager.HasBuff(BuffType::Invincible);
    bool hasItem = player.HasInvincibleItem();

    // 슬롯
    RenderSlot(INVINCIBLE_X, SLOT_Y);

    // 아이콘
    RenderIcon(
        m_txInvincibleItem,
        INVINCIBLE_X + SLOT_SIZE / 2.0f,
        SLOT_Y + SLOT_SIZE / 2.0f,
        ICON_SCALE,
        isActive || hasItem
    );

    // 무적 지속시간
    float ratio{};

    if (isActive)
    {
        float remainingTime = buffManager.GetRemainingTime(BuffType::Invincible);

        ratio = remainingTime / INVINCIBLE_DURATION;

        // 무적 사용 중 황금색 점멸 효과
        float pulse{ (std::sin(remainingTime * 10.0f) + 1.0f) / 2.0f };

        DWORD alpha{ static_cast<DWORD>(60.0f + 100.0f * pulse) };
        DWORD color{ (alpha << 24) | 0x00FFD700 };

        VEC2 position{ INVINCIBLE_X, SLOT_Y };
        VEC2 scale{ SLOT_SCALE, SLOT_SCALE };

        g2_Draw2D(m_txItemSlot, nullptr, &position, &scale,
            nullptr, 0.0f, color);

        // 점멸하는 슬롯 위에 아이콘 다시 출력
        RenderIcon(
            m_txInvincibleItem,
            INVINCIBLE_X + SLOT_SIZE / 2.0f,
            SLOT_Y + SLOT_SIZE / 2.0f,
            ICON_SCALE,
            true
        );
    }

    RenderGauge(INVINCIBLE_X, GAUGE_Y, ratio, INVINCIBLE_GAUGE_COLOR);

    // 무적 사용 중 추가 아이템을 보유하고 있는 경우
    if (isActive && hasItem)
    {
        RECT source{ 55, 55, 56, 56 };

        VEC2 position
        {
            INVINCIBLE_X + SLOT_SIZE - 18.0f,
            SLOT_Y + 8.0f
        };

        VEC2 scale{ 10.0f, 10.0f };

        g2_Draw2D(m_txItemSlot, &source, &position, &scale,
            nullptr, 0.0f, 0xFFFFD700, true);
    }
}

void GameHUD::RenderAmmo(const Player& player) const
{
    const Gun& gun = player.GetGun();

    int ammo = gun.GetAmmo();
    int maxAmmo = gun.GetMaxAmmo();

    // 슬롯
    RenderSlot(AMMO_X, SLOT_Y);

    if (0 >= maxAmmo)
    {
        return;
    }

    // 최대 탄약 수에 맞춰 균등 배치
    float spacing{ SLOT_SIZE / static_cast<float>(maxAmmo + 1) };

    for (int i{}; i < maxAmmo; ++i)
    {
        float centerX{ AMMO_X + spacing * (i + 1) };
        float centerY{ SLOT_Y + SLOT_SIZE / 2.0f };

        RenderIcon(
            m_txAmmoItem,
            centerX,
            centerY,
            AMMO_SCALE,
            i < ammo
        );
    }
}

void GameHUD::RenderSlot(float x, float y) const
{
    VEC2 position{ x, y };
    VEC2 scale{ SLOT_SCALE, SLOT_SCALE };

    g2_Draw2D(m_txItemSlot, nullptr, &position, &scale);
}

void GameHUD::RenderIcon(int textureId, float x, float y, float scale, bool active) const
{
    float width{ g2_TextureWidth(textureId) * scale };
    float height{ g2_TextureHeight(textureId) * scale };

    VEC2 position
    {
        x - width / 2.0f,
        y - height / 2.0f
    };

    VEC2 iconScale{ scale, scale };

    DWORD color{ active ? ACTIVE_COLOR : INACTIVE_COLOR };

    g2_Draw2D(textureId, nullptr, &position, &iconScale,
        nullptr, 0.0f, color);
}

void GameHUD::RenderGauge(float x, float y, float ratio, DWORD color) const
{
    ratio = std::clamp(ratio, 0.0f, 1.0f);

    RECT source{ 55, 55, 56, 56 };

    VEC2 position{ x, y };
    VEC2 backgroundScale{ SLOT_SIZE, GAUGE_HEIGHT };

    // 게이지 배경
    g2_Draw2D(m_txItemSlot, &source, &position, &backgroundScale,
        nullptr, 0.0f, GAUGE_BG_COLOR, true);

    if (0.0f >= ratio)
    {
        return;
    }

    // 남은 지속시간 게이지
    VEC2 gaugeScale{ SLOT_SIZE * ratio, GAUGE_HEIGHT };

    g2_Draw2D(m_txItemSlot, &source, &position, &gaugeScale,
        nullptr, 0.0f, color, true);
}