#include "SceneBegin.h"
#include "App.h"
#include "GameInput.h"
#include <glc2d.h>

namespace
{
    constexpr float BUTTON_SCALE{ 1.0f };

    constexpr float START_BUTTON_Y{ 290.0f };
    constexpr float MENU_BUTTON_Y{ 385.0f };
    constexpr float EXIT_BUTTON_Y{ 480.0f };
}

int SceneBegin::Init()
{
    if (0 > GameScene::Init())
    {
        return -1;
    }

    const ResourceManager& resourceManager = g_pApp->GetResourceManager();

    const TextureManager& textureManager = resourceManager.GetTextureManager();
    const SoundManager& soundManager = resourceManager.GetSoundManager();
    const FontManager& fontManager = resourceManager.GetFontManager();

    // 타이틀 및 버튼 텍스처
    m_txTitle = textureManager.Get(TextureType::TitleLogo);

    int txStart = textureManager.Get(TextureType::ButtonStart);
    int txMenu = textureManager.Get(TextureType::ButtonMenu);
    int txExit = textureManager.Get(TextureType::ButtonExit);

    if (0 > m_txTitle ||
        0 > txStart ||
        0 > txMenu ||
        0 > txExit)
    {
        return -1;
    }

    // 버튼 중앙 배치
    float buttonWidth{ g2_TextureWidth(txStart) * BUTTON_SCALE };
    float buttonX{ (g2_GetScnW() - buttonWidth) / 2.0f };

    if (0 > m_startButton.Init(txStart, buttonX, START_BUTTON_Y, BUTTON_SCALE) ||
        0 > m_menuButton.Init(txMenu, buttonX, MENU_BUTTON_Y, BUTTON_SCALE) ||
        0 > m_exitButton.Init(txExit, buttonX, EXIT_BUTTON_Y, BUTTON_SCALE))
    {
        return -1;
    }

    // 설정 메뉴 초기화
    if (0 > m_settingsMenu.Init(textureManager, fontManager))
    {
        return -1;
    }

    // BGM 재생
    if (soundManager.IsBGMEnabled() &&
        !soundManager.IsPlaying(SoundType::BGM))
    {
        soundManager.Play(SoundType::BGM, true);
    }

    return 0;
}

void SceneBegin::Destroy()
{
    m_startButton.Destroy();
    m_menuButton.Destroy();
    m_exitButton.Destroy();

    m_settingsMenu.Destroy();

    m_txTitle = -1;

    GameScene::Destroy();
}

int SceneBegin::Update()
{
    SoundManager& soundManager = g_pApp->GetResourceManager().GetSoundManager();

    // 설정 메뉴가 열려 있으면 메뉴 입력만 처리
    if (m_settingsMenu.IsOpen())
    {
        m_settingsMenu.Update(soundManager);

        return 0;
    }

    m_startButton.Update();
    m_menuButton.Update();
    m_exitButton.Update();

    // 게임 종료
    if (m_exitButton.IsClicked() ||
        GetGameInput()->IsEscPressed())
    {
        g_pApp->RequestExit();

        return 0;
    }

    // 게임 시작
    if (m_startButton.IsClicked() ||
        GetGameInput()->IsEnterPressed())
    {
        g_pApp->ChangeScene(SCENE_PLAY);

        return 0;
    }

    // 설정 메뉴 열기
    if (m_menuButton.IsClicked())
    {
        m_settingsMenu.Open(soundManager);

        return 0;
    }

    return 0;
}

int SceneBegin::Render()
{
    if (0 > GameScene::Render())
    {
        return -1;
    }

    // 설정 메뉴 출력
    if (m_settingsMenu.IsOpen())
    {
        m_settingsMenu.Render();

        return 0;
    }

    // 타이틀 로고
    VEC2 titleScale{ 0.65f, 0.65f };
    VEC2 titlePos{ 304.0f, 60.0f };

    g2_Draw2D(m_txTitle, nullptr, &titlePos, &titleScale);

    // 시작 화면 버튼
    m_startButton.Render();
    m_menuButton.Render();
    m_exitButton.Render();

    return 0;
}