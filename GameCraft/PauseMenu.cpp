#include "PauseMenu.h"
#include "TextureManager.h"
#include "FontManager.h"
#include "SoundManager.h"
#include "GameInput.h"
#include <glc2d.h>

namespace
{
    constexpr float PANEL_X{ 207.5f };
    constexpr float PANEL_Y{ 132.0f };
    constexpr float PANEL_SCALE{ 1.05f };

    constexpr float BUTTON_SCALE{ 0.7f };

    constexpr float RESUME_BUTTON_Y{ 205.0f };
    constexpr float RESTART_BUTTON_Y{ 270.0f };
    constexpr float MENU_BUTTON_Y{ 335.0f };
    constexpr float TITLE_BUTTON_Y{ 400.0f };
}

int PauseMenu::Init(const TextureManager& textureManager, const FontManager& fontManager)
{
    m_txPanel = textureManager.Get(TextureType::MenuPanel);
    m_titleFont = fontManager.Get(FontType::Normal);

    int txResume = textureManager.Get(TextureType::ButtonResume);
    int txRestart = textureManager.Get(TextureType::ButtonRestart);
    int txMenu = textureManager.Get(TextureType::ButtonMenu);
    int txTitle = textureManager.Get(TextureType::ButtonTitle);

    if (0 > m_txPanel ||
        0 > m_titleFont ||
        0 > txResume ||
        0 > txRestart ||
        0 > txMenu ||
        0 > txTitle)
    {
        return -1;
    }

    float buttonWidth{ g2_TextureWidth(txResume) * BUTTON_SCALE };
    float buttonX{ (g2_GetScnW() - buttonWidth) / 2.0f };

    if (0 > m_resumeButton.Init(txResume, buttonX, RESUME_BUTTON_Y, BUTTON_SCALE) ||
        0 > m_restartButton.Init(txRestart, buttonX, RESTART_BUTTON_Y, BUTTON_SCALE) ||
        0 > m_menuButton.Init(txMenu, buttonX, MENU_BUTTON_Y, BUTTON_SCALE) ||
        0 > m_titleButton.Init(txTitle, buttonX, TITLE_BUTTON_Y, BUTTON_SCALE))
    {
        return -1;
    }

    // 설정 메뉴 초기화
    if (0 > m_settingsMenu.Init(textureManager, fontManager))
    {
        return -1;
    }

    m_isOpen = false;

    return 0;
}

void PauseMenu::Destroy()
{
    m_resumeButton.Destroy();
    m_restartButton.Destroy();
    m_menuButton.Destroy();
    m_titleButton.Destroy();

    m_settingsMenu.Destroy();

    m_txPanel = -1;
    m_titleFont = -1;

    m_isOpen = false;
}

void PauseMenu::Open()
{
    m_settingsMenu.Close();

    m_isOpen = true;
}

void PauseMenu::Close()
{
    m_settingsMenu.Close();

    m_isOpen = false;
}

PauseAction PauseMenu::Update(SoundManager& soundManager)
{
    if (!m_isOpen)
    {
        return PauseAction::None;
    }

    // 설정 메뉴가 열려 있으면 설정 메뉴 입력만 처리
    if (m_settingsMenu.IsOpen())
    {
        m_settingsMenu.Update(soundManager);

        return PauseAction::None;
    }

    m_resumeButton.Update();
    m_restartButton.Update();
    m_menuButton.Update();
    m_titleButton.Update();

    // 게임 재개
    if (m_resumeButton.IsClicked() ||
        GetGameInput()->IsEscPressed())
    {
        return PauseAction::Resume;
    }

    // 게임 재시작
    if (m_restartButton.IsClicked())
    {
        return PauseAction::Restart;
    }

    // 설정 메뉴
    if (m_menuButton.IsClicked())
    {
        m_settingsMenu.Open(soundManager);

        return PauseAction::None;
    }

    // 시작 화면으로 이동
    if (m_titleButton.IsClicked())
    {
        return PauseAction::Title;
    }

    return PauseAction::None;
}

void PauseMenu::Render() const
{
    if (!m_isOpen)
    {
        return;
    }

    // 설정 메뉴 출력
    if (m_settingsMenu.IsOpen())
    {
        m_settingsMenu.Render();

        return;
    }

    // 일시정지 패널
    VEC2 panelPos{ PANEL_X, PANEL_Y };
    VEC2 panelScale{ PANEL_SCALE, PANEL_SCALE };

    g2_Draw2D(m_txPanel, nullptr, &panelPos, &panelScale);

    // 제목
    g2_FontDrawText(m_titleFont, { 208, 150, 816, 195 },
        0xFFFFCE76, "PAUSED");

    // 메뉴 버튼
    m_resumeButton.Render();
    m_restartButton.Render();
    m_menuButton.Render();
    m_titleButton.Render();
}

bool PauseMenu::IsOpen() const
{
    return m_isOpen;
}