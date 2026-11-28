#pragma once
#include <glc2d.h>

class Player;
class TextureManager;
class FontManager;

class GameHUD
{
public:
    int Init(const TextureManager& textureManager, const FontManager& fontManager);
    void Destroy();
    void Render(int score, const Player& player) const;

private:
    void RenderScore(int score) const;
    void RenderSpeed(const Player& player) const;
    void RenderInvincible(const Player& player) const;
    void RenderAmmo(const Player& player) const;

    void RenderSlot(float x, float y) const;
    void RenderIcon(int textureId, float x, float y, float scale, bool active) const;
    void RenderGauge(float x, float y, float ratio, DWORD color) const;

private:
    int m_scoreFont{ -1 };
    int m_numberFont{ -1 };

    int m_txScorePanel{ -1 };
    int m_txItemSlot{ -1 };

    int m_txSpeedItem{ -1 };
    int m_txInvincibleItem{ -1 };
    int m_txAmmoItem{ -1 };
};