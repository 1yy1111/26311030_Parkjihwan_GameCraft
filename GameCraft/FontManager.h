#pragma once
#include "ResourceType.h"
#include <unordered_map>
#include <string>

class FontManager
{
public:
    int Register(const std::string& path);
    int Create(FontType type, const std::string& name, int size);
    int Get(FontType type) const;

    void Clear();

private:
    std::unordered_map<FontType, int> m_fonts{};
};