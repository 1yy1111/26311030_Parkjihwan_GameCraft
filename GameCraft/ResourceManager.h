#pragma once
#include "TextureManager.h"
#include "SoundManager.h"
#include "FontManager.h"

class ResourceManager
{
public:
    int Init();
    void Destroy();

    TextureManager& GetTextureManager();
    const TextureManager& GetTextureManager() const;

    SoundManager& GetSoundManager();
    const SoundManager& GetSoundManager() const;

    FontManager& GetFontManager();
    const FontManager& GetFontManager() const;

private:
    int LoadTextures();
    int LoadSounds();
    int LoadFonts();

private:
    TextureManager m_textureManager{};
    SoundManager m_soundManager{};
    FontManager m_fontManager{};
};