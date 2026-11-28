#include "SceneResult.h"
#include "App.h"
#include "GameInput.h"
#include <glc2d.h>

namespace
{
    // 결과 화면 패널
    constexpr float PANEL_SCALE{ 1.5f };

    // 버튼 설정
    constexpr float BUTTON_SCALE{ 0.8f };

    constexpr float RESTART_BUTTON_Y{ 290.0f };
    constexpr float TITLE_BUTTON_Y{ 370.0f };
    constexpr float EXIT_BUTTON_Y{ 450.0f };

    // 텍스트 색상
    constexpr DWORD TITLE_COLOR{ 0xFFFF7777 };
    constexpr DWORD SCORE_COLOR{ 0xFFFFE7B0 };
}

int SceneResult::Init()
{
    if (0 > GameScene::Init())
    {
        return -1;
    }

    const ResourceManager& resourceManager = g_pApp->GetResourceManager();

    const TextureManager& textureManager = resourceManager.GetTextureManager();
    const FontManager& fontManager = resourceManager.GetFontManager();

    // 결과 화면 리소스
    m_txPanel = textureManager.Get(TextureType::MenuPanel);
    m_scoreFont = fontManager.Get(FontType::Score);
    m_resultTitleFont = fontManager.Get(FontType::ResultTitle);

    int txRestart = textureManager.Get(TextureType::ButtonRestart);
    int txTitle = textureManager.Get(TextureType::ButtonTitle);
    int txExit = textureManager.Get(TextureType::ButtonExit);

    if (0 > m_txPanel ||
        0 > m_scoreFont ||
        0 > m_resultTitleFont ||
        0 > txRestart ||
        0 > txTitle ||
        0 > txExit)
    {
        return -1;
    }

    // 최종 점수 저장
    m_finalScore = g_pApp->GetFinalScore();

    // 버튼 중앙 배치
    float buttonWidth{ g2_TextureWidth(txRestart) * BUTTON_SCALE };
    float buttonX{ (g2_GetScnW() - buttonWidth) / 2.0f };

    if (0 > m_restartButton.Init(txRestart, buttonX, RESTART_BUTTON_Y, BUTTON_SCALE) ||
        0 > m_titleButton.Init(txTitle, buttonX, TITLE_BUTTON_Y, BUTTON_SCALE) ||
        0 > m_exitButton.Init(txExit, buttonX, EXIT_BUTTON_Y, BUTTON_SCALE))
    {
        return -1;
    }

    return 0;
}

void SceneResult::Destroy()
{
    m_restartButton.Destroy();
    m_titleButton.Destroy();
    m_exitButton.Destroy();

    m_txPanel = -1;
    m_scoreFont = -1;
    m_resultTitleFont = -1;

    m_finalScore = 0;

    GameScene::Destroy();
}

int SceneResult::Update()
{
    m_restartButton.Update();
    m_titleButton.Update();
    m_exitButton.Update();

    // 게임 재시작
    if (m_restartButton.IsClicked() ||
        GetGameInput()->IsEnterPressed())
    {
        g_pApp->ChangeScene(SCENE_PLAY);

        return 0;
    }

    // 시작 화면으로 이동
    if (m_titleButton.IsClicked() ||
        GetGameInput()->IsEscPressed())
    {
        g_pApp->ChangeScene(SCENE_BEGIN);

        return 0;
    }

    // 게임 종료
    if (m_exitButton.IsClicked())
    {
        g_pApp->RequestExit();

        return 0;
    }

    return 0;
}

int SceneResult::Render()
{
    if (0 > GameScene::Render())
    {
        return -1;
    }

    // 배경 어둡게 처리
    RECT source{ 0, 0, 1, 1 };
    VEC2 position{ 0.0f, 0.0f };

    VEC2 scale
    {
        static_cast<float>(g2_GetScnW()),
        static_cast<float>(g2_GetScnH())
    };

    g2_Draw2D(m_txBg, &source, &position, &scale,
        nullptr, 0.0f, 0x80000000, true);

    // 결과 화면 패널 중앙 배치
    float panelWidth{ g2_TextureWidth(m_txPanel) * PANEL_SCALE };
    float panelHeight{ g2_TextureHeight(m_txPanel) * PANEL_SCALE };

    VEC2 panelPos
    {
        (g2_GetScnW() - panelWidth) / 2.0f,
        (g2_GetScnH() - panelHeight) / 2.0f
    };

    VEC2 panelScale{ PANEL_SCALE, PANEL_SCALE };

    g2_Draw2D(m_txPanel, nullptr, &panelPos, &panelScale);

    // 게임오버 문구
    g2_FontDrawText(m_resultTitleFont, { 383, 88 }, TITLE_COLOR,
        "GAME OVER");

    // 최종 점수
    g2_FontDrawText(m_scoreFont, { 441, 175 }, 0xFFFFFFFF,
        "FINAL SCORE");

    g2_FontDrawText(m_font, { 482, 215 }, SCORE_COLOR,
        "%03d", m_finalScore);

    // 버튼 출력
    m_restartButton.Render();
    m_titleButton.Render();
    m_exitButton.Render();

    return 0;
}