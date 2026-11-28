#pragma once
#include "Button.h"
#include "SettingsMenu.h"

class TextureManager;
class FontManager;
class SoundManager;

enum class PauseAction
{
    None,
    Resume,
    Restart,
    Title
};

class PauseMenu
{
public:
    int Init(const TextureManager& textureManager, const FontManager& fontManager);
    void Destroy();

    void Open();
    void Close();

    PauseAction Update(SoundManager& soundManager);
    void Render() const;

    bool IsOpen() const;

private:
    Button m_resumeButton{};
    Button m_restartButton{};
    Button m_menuButton{};
    Button m_titleButton{};

    SettingsMenu m_settingsMenu{};

    int m_txPanel{ -1 };
    int m_titleFont{ -1 };

    bool m_isOpen{};
};