#include "FontManager.h"
#include <glc2d.h>

int FontManager::Register(const std::string& path)
{
    return g2_FontRegisterFile(path.c_str());
}

int FontManager::Create(FontType type, const std::string& name, int size)
{
    auto iter = m_fonts.find(type);

    if (m_fonts.end() != iter)
    {
        return iter->second;
    }

    int font = g2_FontCreate(name.c_str(), size);

    if (0 > font)
    {
        return -1;
    }

    m_fonts.emplace(type, font);

    return font;
}

int FontManager::Get(FontType type) const
{
    auto iter = m_fonts.find(type);

    if (m_fonts.end() == iter)
    {
        return -1;
    }

    return iter->second;
}

void FontManager::Clear()
{
    m_fonts.clear();
}