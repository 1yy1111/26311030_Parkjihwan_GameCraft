#include "GameScene.h"
#include "App.h"

int GameScene::Init()
{
    const ResourceManager& resourceManager = g_pApp->GetResourceManager();

    const TextureManager& textureManager = resourceManager.GetTextureManager();
    const FontManager& fontManager = resourceManager.GetFontManager();

    m_txBg = textureManager.Get(TextureType::Background);
    m_font = fontManager.Get(FontType::Normal);

    if (0 > m_txBg || 0 > m_font)
    {
        return -1;
    }

    float bgTexW{ static_cast<float>(g2_TextureWidth(m_txBg)) };
    float bgTexH{ static_cast<float>(g2_TextureHeight(m_txBg)) };

    if (0.0f >= bgTexW || 0.0f >= bgTexH)
    {
        return -1;
    }

    m_bgScale =
    {
        g2_GetScnW() / bgTexW,
        g2_GetScnH() / bgTexH
    };

    return 0;
}

void GameScene::Destroy()
{
    m_txBg = -1;
    m_font = -1;

    m_bgScale = { 1.0f, 1.0f };
}

int GameScene::Update()
{
    return 0;
}

int GameScene::Render()
{
    g2_Draw2D(m_txBg, nullptr, nullptr, &m_bgScale);

    return 0;
}