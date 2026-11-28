#include "TextureManager.h"
#include <glc2d.h>

int TextureManager::Load(TextureType type, const std::string& path)
{
    auto iter = m_textures.find(type);

    if (m_textures.end() != iter)
    {
        return iter->second;
    }

    int texture = g2_TextureLoad(path.c_str(), 0);

    if (0 > texture)
    {
        return -1;
    }

    m_textures.emplace(type, texture);

    return texture;
}

int TextureManager::Get(TextureType type) const
{
    auto iter = m_textures.find(type);

    if (m_textures.end() == iter)
    {
        return -1;
    }

    return iter->second;
}

void TextureManager::ReleaseAll()
{
    for (const auto& texture : m_textures)
    {
        g2_TextureRelease(texture.second);
    }

    m_textures.clear();
}