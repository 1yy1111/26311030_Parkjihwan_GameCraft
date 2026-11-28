#include "ResourceManager.h"

int ResourceManager::Init()
{
    if (0 > LoadTextures() ||
        0 > LoadSounds() ||
        0 > LoadFonts())
    {
        Destroy();
        return -1;
    }

    return 0;
}

void ResourceManager::Destroy()
{
    m_fontManager.Clear();
    m_soundManager.ReleaseAll();
    m_textureManager.ReleaseAll();
}

TextureManager& ResourceManager::GetTextureManager()
{
    return m_textureManager;
}

const TextureManager& ResourceManager::GetTextureManager() const
{
    return m_textureManager;
}

SoundManager& ResourceManager::GetSoundManager()
{
    return m_soundManager;
}

const SoundManager& ResourceManager::GetSoundManager() const
{
    return m_soundManager;
}

FontManager& ResourceManager::GetFontManager()
{
    return m_fontManager;
}

const FontManager& ResourceManager::GetFontManager() const
{
    return m_fontManager;
}

int ResourceManager::LoadTextures()
{
    // 배경 및 타이틀
    if (0 > m_textureManager.Load(TextureType::Background, "resource/Texture/Background/bg_lane.png") ||
        0 > m_textureManager.Load(TextureType::TitleLogo, "resource/Texture/Ui/title_logo.png"))
    {
        return -1;
    }

    // 플레이어
    if (0 > m_textureManager.Load(TextureType::Player, "resource/Texture/Player/pin.png") ||
        0 > m_textureManager.Load(TextureType::PlayerGun, "resource/Texture/Player/pin_gun.png"))
    {
        return -1;
    }

    // 볼링공
    if (0 > m_textureManager.Load(TextureType::StraightBallRoll, "resource/Texture/Ball/ball_red_roll.png") ||
        0 > m_textureManager.Load(TextureType::StraightBallDestroy, "resource/Texture/Ball/ball_red_destroy.png") ||
        0 > m_textureManager.Load(TextureType::CurveBallRoll, "resource/Texture/Ball/ball_green_roll.png") ||
        0 > m_textureManager.Load(TextureType::CurveBallDestroy, "resource/Texture/Ball/ball_green_destroy.png") ||
        0 > m_textureManager.Load(TextureType::ZigzagBallRoll, "resource/Texture/Ball/ball_blue_roll.png") ||
        0 > m_textureManager.Load(TextureType::ZigzagBallDestroy, "resource/Texture/Ball/ball_blue_destroy.png") ||
        0 > m_textureManager.Load(TextureType::BounceBallRoll, "resource/Texture/Ball/ball_yellow_roll.png") ||
        0 > m_textureManager.Load(TextureType::BounceBallDestroy, "resource/Texture/Ball/ball_yellow_destroy.png"))
    {
        return -1;
    }

    // 아이템
    if (0 > m_textureManager.Load(TextureType::SpeedItem, "resource/Texture/Item/item_speed.png") ||
        0 > m_textureManager.Load(TextureType::InvincibleItem, "resource/Texture/Item/item_invincible.png") ||
        0 > m_textureManager.Load(TextureType::AmmoItem, "resource/Texture/Item/item_ammo.png"))
    {
        return -1;
    }

    // 버튼
    if (0 > m_textureManager.Load(TextureType::ButtonStart, "resource/Texture/Ui/Button/btn_start.png") ||
        0 > m_textureManager.Load(TextureType::ButtonMenu, "resource/Texture/Ui/Button/btn_menu.png") ||
        0 > m_textureManager.Load(TextureType::ButtonBack, "resource/Texture/Ui/Button/btn_back.png") ||
        0 > m_textureManager.Load(TextureType::ButtonResume, "resource/Texture/Ui/Button/btn_resume.png") ||
        0 > m_textureManager.Load(TextureType::ButtonRestart, "resource/Texture/Ui/Button/btn_restart.png") ||
        0 > m_textureManager.Load(TextureType::ButtonTitle, "resource/Texture/Ui/Button/btn_title.png") ||
        0 > m_textureManager.Load(TextureType::ButtonExit, "resource/Texture/Ui/Button/btn_exit.png"))
    {
        return -1;
    }

    // 메뉴 패널
    if (0 > m_textureManager.Load(TextureType::MenuPanel, "resource/Texture/Ui/Panel/menu_panel.png"))
    {
        return -1;
    }

    // 사운드 설정 버튼
    if (0 > m_textureManager.Load(TextureType::ButtonOnSelected, "resource/Texture/Ui/Button/btn_on_selected.png") ||
        0 > m_textureManager.Load(TextureType::ButtonOnUnselected, "resource/Texture/Ui/Button/btn_on_unselected.png") ||
        0 > m_textureManager.Load(TextureType::ButtonOffSelected, "resource/Texture/Ui/Button/btn_off_selected.png") ||
        0 > m_textureManager.Load(TextureType::ButtonOffUnselected, "resource/Texture/Ui/Button/btn_off_unselected.png"))
    {
        return -1;
    }

    // HUD
    if (0 > m_textureManager.Load(TextureType::HudScorePanel, "resource/Texture/Ui/HUD/hud_score_panel.png") ||
        0 > m_textureManager.Load(TextureType::HudItemSlot, "resource/Texture/Ui/HUD/hud_item_slot.png"))
    {
        return -1;
    }

    return 0;
}

int ResourceManager::LoadSounds()
{
    if (0 > m_soundManager.Load(SoundType::BGM, "resource/Sound/BGM/bgm_play.mp3"))
    {
        return -1;
    }

    if (0 > m_soundManager.Load(SoundType::GameStart, "resource/Sound/SFX/game_start.mp3") ||
        0 > m_soundManager.Load(SoundType::GameOver, "resource/Sound/SFX/game_over.mp3") ||
        0 > m_soundManager.Load(SoundType::ItemPickup, "resource/Sound/SFX/item_pickup.mp3") ||
        0 > m_soundManager.Load(SoundType::GunShoot, "resource/Sound/SFX/gun_shoot.mp3") ||
        0 > m_soundManager.Load(SoundType::BallDestroy, "resource/Sound/SFX/ball_destroy.mp3"))
    {
        return -1;
    }

    return 0;
}

int ResourceManager::LoadFonts()
{
    if (0 >= m_fontManager.Register("resource/Font/neodgm.ttf"))
    {
        return -1;
    }

    if (0 > m_fontManager.Create(FontType::Normal, "Neo둥근모", 40) ||
        0 > m_fontManager.Create(FontType::Score, "Neo둥근모", 24) ||
        0 > m_fontManager.Create(FontType::ResultTitle, "Neo둥근모", 56))
    {
        return -1;
    }

    return 0;
}