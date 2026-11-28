#include "SettingsMenu.h"
#include "TextureManager.h"
#include "FontManager.h"
#include "SoundManager.h"
#include "GameInput.h"
#include <glc2d.h>

namespace
{
    // 메뉴 패널
    constexpr float PANEL_X{ 91.5f };
    constexpr float PANEL_Y{ 40.0f };
    constexpr float PANEL_SCALE{ 1.45f };

    // BACK 버튼
    constexpr float BACK_BUTTON_Y{ 520.0f };
    constexpr float BACK_BUTTON_SCALE{ 0.65f };

    // 사운드 설정 버튼
    constexpr float SOUND_BUTTON_SCALE{ 1.2f };

    constexpr float ON_BUTTON_X{ 500.0f };
    constexpr float OFF_BUTTON_X{ 630.0f };

    constexpr float BGM_BUTTON_Y{ 352.0f };
    constexpr float SFX_BUTTON_Y{ 425.0f };

    // 텍스트 색상
    constexpr DWORD TITLE_COLOR{ 0xFFFFCE76 };
    constexpr DWORD TEXT_COLOR{ 0xFFFFFFFF };
}

int SettingsMenu::Init(const TextureManager& textureManager, const FontManager& fontManager)
{
    // 패널
    m_txPanel = textureManager.Get(TextureType::MenuPanel);

    // 사운드 설정 버튼
    m_txOnSelected = textureManager.Get(TextureType::ButtonOnSelected);
    m_txOnUnselected = textureManager.Get(TextureType::ButtonOnUnselected);

    m_txOffSelected = textureManager.Get(TextureType::ButtonOffSelected);
    m_txOffUnselected = textureManager.Get(TextureType::ButtonOffUnselected);

    // 폰트
    m_titleFont = fontManager.Get(FontType::Normal);
    m_textFont = fontManager.Get(FontType::Score);

    int txBack = textureManager.Get(TextureType::ButtonBack);

    // 리소스 확인
    if (0 > m_txPanel ||
        0 > m_txOnSelected ||
        0 > m_txOnUnselected ||
        0 > m_txOffSelected ||
        0 > m_txOffUnselected ||
        0 > m_titleFont ||
        0 > m_textFont ||
        0 > txBack)
    {
        return -1;
    }

    // BACK 버튼 중앙 배치
    float buttonWidth{ g2_TextureWidth(txBack) * BACK_BUTTON_SCALE };
    float buttonX{ (g2_GetScnW() - buttonWidth) / 2.0f };

    if (0 > m_backButton.Init(txBack, buttonX, BACK_BUTTON_Y, BACK_BUTTON_SCALE))
    {
        return -1;
    }

    // BGM 설정 버튼 초기화
    if (0 > m_bgmOnButton.Init(m_txOnSelected, ON_BUTTON_X, BGM_BUTTON_Y, SOUND_BUTTON_SCALE) ||
        0 > m_bgmOffButton.Init(m_txOffUnselected, OFF_BUTTON_X, BGM_BUTTON_Y, SOUND_BUTTON_SCALE))
    {
        return -1;
    }

    // SFX 설정 버튼 초기화
    if (0 > m_sfxOnButton.Init(m_txOnSelected, ON_BUTTON_X, SFX_BUTTON_Y, SOUND_BUTTON_SCALE) ||
        0 > m_sfxOffButton.Init(m_txOffUnselected, OFF_BUTTON_X, SFX_BUTTON_Y, SOUND_BUTTON_SCALE))
    {
        return -1;
    }

    m_isOpen = false;

    return 0;
}

void SettingsMenu::Destroy()
{
    m_backButton.Destroy();

    m_bgmOnButton.Destroy();
    m_bgmOffButton.Destroy();

    m_sfxOnButton.Destroy();
    m_sfxOffButton.Destroy();

    m_txPanel = -1;

    m_txOnSelected = -1;
    m_txOnUnselected = -1;

    m_txOffSelected = -1;
    m_txOffUnselected = -1;

    m_titleFont = -1;
    m_textFont = -1;

    m_isOpen = false;
}

void SettingsMenu::Open(const SoundManager& soundManager)
{
    UpdateSoundButtons(soundManager);

    m_isOpen = true;
}

void SettingsMenu::Close()
{
    m_isOpen = false;
}

void SettingsMenu::Update(SoundManager& soundManager)
{
    if (!m_isOpen)
    {
        return;
    }

    m_backButton.Update();

    // 설정 메뉴 닫기
    if (m_backButton.IsClicked() ||
        GetGameInput()->IsEscPressed())
    {
        Close();

        return;
    }

    // 사운드 버튼 입력 처리
    m_bgmOnButton.Update();
    m_bgmOffButton.Update();

    m_sfxOnButton.Update();
    m_sfxOffButton.Update();

    // BGM 설정
    if (m_bgmOnButton.IsClicked())
    {
        soundManager.SetBGMEnabled(true);
    }
    else if (m_bgmOffButton.IsClicked())
    {
        soundManager.SetBGMEnabled(false);
    }

    // SFX 설정
    if (m_sfxOnButton.IsClicked())
    {
        soundManager.SetSFXEnabled(true);
    }
    else if (m_sfxOffButton.IsClicked())
    {
        soundManager.SetSFXEnabled(false);
    }

    // 설정 상태에 따른 버튼 이미지 변경
    UpdateSoundButtons(soundManager);
}

void SettingsMenu::Render() const
{
    if (!m_isOpen)
    {
        return;
    }

    VEC2 panelPos{ PANEL_X, PANEL_Y };
    VEC2 panelScale{ PANEL_SCALE, PANEL_SCALE };

    g2_Draw2D(m_txPanel, nullptr, &panelPos, &panelScale);

    RenderGuide();
    RenderSound();

    m_backButton.Render();
}

bool SettingsMenu::IsOpen() const
{
    return m_isOpen;
}

void SettingsMenu::UpdateSoundButtons(const SoundManager& soundManager)
{
    bool isBGMEnabled = soundManager.IsBGMEnabled();
    bool isSFXEnabled = soundManager.IsSFXEnabled();

    // BGM 버튼 이미지 변경
    m_bgmOnButton.SetTexture(
        isBGMEnabled ? m_txOnSelected : m_txOnUnselected);

    m_bgmOffButton.SetTexture(
        isBGMEnabled ? m_txOffUnselected : m_txOffSelected);

    // SFX 버튼 이미지 변경
    m_sfxOnButton.SetTexture(
        isSFXEnabled ? m_txOnSelected : m_txOnUnselected);

    m_sfxOffButton.SetTexture(
        isSFXEnabled ? m_txOffUnselected : m_txOffSelected);
}

void SettingsMenu::RenderGuide() const
{
    // 게임 설명 제목
    g2_FontDrawText(m_titleFont, { 160, 70 }, TITLE_COLOR,
        "HOW TO PLAY");

    // 게임 설명
    g2_FontDrawText(m_textFont, { 160, 120 }, TEXT_COLOR,
        "Survive and dodge the bowling balls!");

    // 조작법
    g2_FontDrawText(m_textFont, { 160, 160 }, TITLE_COLOR,
        "A / D");

    g2_FontDrawText(m_textFont, { 360, 160 }, TEXT_COLOR,
        "Move Left / Right");

    g2_FontDrawText(m_textFont, { 160, 195 }, TITLE_COLOR,
        "S");

    g2_FontDrawText(m_textFont, { 360, 195 }, TEXT_COLOR,
        "Use Invincibility");

    g2_FontDrawText(m_textFont, { 160, 230 }, TITLE_COLOR,
        "SPACE");

    g2_FontDrawText(m_textFont, { 360, 230 }, TEXT_COLOR,
        "Shoot");

    g2_FontDrawText(m_textFont, { 160, 265 }, TITLE_COLOR,
        "ESC");

    g2_FontDrawText(m_textFont, { 360, 265 }, TEXT_COLOR,
        "Pause");
}

void SettingsMenu::RenderSound() const
{
    g2_FontDrawText(m_titleFont, { 160, 305 }, TITLE_COLOR,
        "SOUND SETTINGS");

    // BGM
    g2_FontDrawText(m_textFont, { 160, 368 }, TEXT_COLOR,
        "BGM");

    m_bgmOnButton.Render();
    m_bgmOffButton.Render();

    // SFX
    g2_FontDrawText(m_textFont, { 160, 441 }, TEXT_COLOR,
        "SFX");

    m_sfxOnButton.Render();
    m_sfxOffButton.Render();
}