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

void SoundManager::ReleaseAll()
{
    for (const auto& sound : m_sounds)
    {
        g2_SoundStop(sound.second);
        g2_SoundRelease(sound.second);
    }

    m_sounds.clear();
}