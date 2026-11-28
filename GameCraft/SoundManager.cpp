#include "SoundManager.h"
#include <glc2d.h>

int SoundManager::Load(SoundType type, const std::string& path)
{
    auto iter = m_sounds.find(type);

    if (m_sounds.end() != iter)
    {
        return iter->second;
    }

    int sound = g2_SoundLoad(path.c_str());

    if (0 > sound)
    {
        return -1;
    }

    m_sounds.emplace(type, sound);

    return sound;
}

int SoundManager::Get(SoundType type) const
{
    auto iter = m_sounds.find(type);

    if (m_sounds.end() == iter)
    {
        return -1;
    }

    return iter->second;
}

void SoundManager::Play(SoundType type, bool loop) const
{
    // 사운드 종류에 따른 재생 여부 확인
    if (SoundType::BGM == type)
    {
        if (!m_isBGMEnabled)
        {
            return;
        }
    }
    else
    {
        if (!m_isSFXEnabled)
        {
            return;
        }
    }

    int sound = Get(type);

    if (0 > sound)
    {
        return;
    }

    g2_SoundReset(sound);
    g2_SoundPlay(sound, loop);
}

void SoundManager::Stop(SoundType type) const
{
    int sound = Get(type);

    if (0 > sound)
    {
        return;
    }

    g2_SoundStop(sound);
}

void SoundManager::Reset(SoundType type) const
{
    int sound = Get(type);

    if (0 > sound)
    {
        return;
    }

    g2_SoundReset(sound);
}

bool SoundManager::IsPlaying(SoundType type) const
{
    int sound = Get(type);

    if (0 > sound)
    {
        return false;
    }

    return g2_SoundIsPlaying(sound);
}

void SoundManager::SetBGMEnabled(bool enabled)
{
    if (m_isBGMEnabled == enabled)
    {
        return;
    }

    m_isBGMEnabled = enabled;

    if (m_isBGMEnabled)
    {
        Play(SoundType::BGM, true);
    }
    else
    {
        Stop(SoundType::BGM);
    }
}

void SoundManager::SetSFXEnabled(bool enabled)
{
    if (m_isSFXEnabled == enabled)
    {
        return;
    }

    m_isSFXEnabled = enabled;

    // 재생 중인 모든 효과음 정지
    if (!m_isSFXEnabled)
    {
        for (const auto& sound : m_sounds)
        {
            if (SoundType::BGM != sound.first)
            {
                g2_SoundStop(sound.second);
            }
        }
    }
}

bool SoundManager::IsBGMEnabled() const
{
    return m_isBGMEnabled;
}

bool SoundManager::IsSFXEnabled() const
{
    return m_isSFXEnabled;
}

void SoundManager::ReleaseAll()
{
    for (const auto& sound : m_sounds)
    {
        g2_SoundStop(sound.second);
        g2_SoundRelease(sound.second);
    }

    m_sounds.clear();
}