#pragma once
#include "ResourceType.h"
#include <unordered_map>
#include <string>

class TextureManager
{
public:
    int Load(TextureType type, const std::string& path);
    int Get(TextureType type) const;

    void ReleaseAll();

private:
    std::unordered_map<TextureType, int> m_textures{};
};