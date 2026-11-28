#pragma once
#include "ResourceType.h"
#include <unordered_map>
#include <string>

class SoundManager
{
public:
    int Load(SoundType type, const std::string& path);
    int Get(SoundType type) const;

    void Play(SoundType type, bool loop = false) const;
    void Stop(SoundType type) const;
    void Reset(SoundType type) const;

    bool IsPlaying(SoundType type) const;

    void SetBGMEnabled(bool enabled);
    void SetSFXEnabled(bool enabled);

    bool IsBGMEnabled() const;
    bool IsSFXEnabled() const;

    void ReleaseAll();

private:
    std::unordered_map<SoundType, int> m_sounds{};

    bool m_isBGMEnabled{ true };
    bool m_isSFXEnabled{ true };
};