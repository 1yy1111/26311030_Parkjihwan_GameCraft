#pragma once
#include <glc2d.h>

class Button
{
public:
    int Init(int textureId, float x, float y, float scale = 1.0f);
    void Destroy();

    void Update();
    void Render() const;

    void SetTexture(int textureId);
    void SetEnabled(bool enabled);

    bool IsHovered() const;
    bool IsClicked() const;
    bool IsEnabled() const;

private:
    bool CheckMouseOver() const;

private:
    int m_textureId{ -1 };

    float m_posX{};
    float m_posY{};

    float m_width{};
    float m_height{};
    float m_scale{ 1.0f };

    bool m_isHovered{};
    bool m_isPressed{};
    bool m_isClicked{};
    bool m_isEnabled{ true };
};