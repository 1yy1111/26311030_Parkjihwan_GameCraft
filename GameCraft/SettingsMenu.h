#pragma once
#include "Button.h"

class TextureManager;
class FontManager;
class SoundManager;

class SettingsMenu
{
public:
    int Init(const TextureManager& textureManager, const FontManager& fontManager);
    void Destroy();

    void Open(const SoundManager& soundManager);
    void Close();

    void Update(SoundManager& soundManager);
    void Render() const;

    bool IsOpen() const;

private:
    void UpdateSoundButtons(const SoundManager& soundManager);

    void RenderGuide() const;
    void RenderSound() const;

private:
    Button m_backButton{};

    Button m_bgmOnButton{};
    Button m_bgmOffButton{};

    Button m_sfxOnButton{};
    Button m_sfxOffButton{};

    int m_txPanel{ -1 };

    int m_txOnSelected{ -1 };
    int m_txOnUnselected{ -1 };

    int m_txOffSelected{ -1 };
    int m_txOffUnselected{ -1 };

    int m_titleFont{ -1 };
    int m_textFont{ -1 };

    bool m_isOpen{};
};