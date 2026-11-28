#include "Button.h"
#include "GameInput.h"

namespace
{
    constexpr DWORD NORMAL_COLOR{ 0xFFFFFFFF };
    constexpr DWORD HOVER_COLOR{ 0xFFFFE0A0 };
    constexpr DWORD PRESSED_COLOR{ 0xFFAAAAAA };
    constexpr DWORD DISABLED_COLOR{ 0xFF777777 };
}

int Button::Init(int textureId, float x, float y, float scale)
{
    if (0 > textureId || 0.0f >= scale)
    {
        return -1;
    }

    m_textureId = textureId;

    m_posX = x;
    m_posY = y;
    m_scale = scale;

    m_width = g2_TextureWidth(m_textureId) * m_scale;
    m_height = g2_TextureHeight(m_textureId) * m_scale;

    m_isHovered = false;
    m_isPressed = false;
    m_isClicked = false;
    m_isEnabled = true;

    return 0;
}

void Button::Destroy()
{
    m_textureId = -1;

    m_posX = 0.0f;
    m_posY = 0.0f;

    m_width = 0.0f;
    m_height = 0.0f;
    m_scale = 1.0f;

    m_isHovered = false;
    m_isPressed = false;
    m_isClicked = false;
    m_isEnabled = false;
}

void Button::Update()
{
    m_isHovered = false;
    m_isPressed = false;
    m_isClicked = false;

    if (!m_isEnabled || 0 > m_textureId)
    {
        return;
    }

    m_isHovered = CheckMouseOver();

    if (!m_isHovered)
    {
        return;
    }

    int mouseEvent = GetGameInput()->GetMouseEvent(0);

    m_isPressed = (EINPUT_DOWN == mouseEvent ||
        EINPUT_PRESS == mouseEvent);

    m_isClicked = (EINPUT_DOWN == mouseEvent);
}

void Button::Render() const
{
    if (0 > m_textureId)
    {
        return;
    }

    DWORD color{ NORMAL_COLOR };

    if (!m_isEnabled)
    {
        color = DISABLED_COLOR;
    }
    else if (m_isPressed)
    {
        color = PRESSED_COLOR;
    }
    else if (m_isHovered)
    {
        color = HOVER_COLOR;
    }

    VEC2 position{ m_posX, m_posY };
    VEC2 scale{ m_scale, m_scale };

    g2_Draw2D(m_textureId, nullptr, &position, &scale,
        nullptr, 0.0f, color);
}

void Button::SetTexture(int textureId)
{
    if (0 > textureId || textureId == m_textureId)
    {
        return;
    }

    m_textureId = textureId;

    m_width = g2_TextureWidth(m_textureId) * m_scale;
    m_height = g2_TextureHeight(m_textureId) * m_scale;
}

void Button::SetEnabled(bool enabled)
{
    m_isEnabled = enabled;

    if (!m_isEnabled)
    {
        m_isHovered = false;
        m_isPressed = false;
        m_isClicked = false;
    }
}

bool Button::IsHovered() const
{
    return m_isHovered;
}

bool Button::IsClicked() const
{
    return m_isClicked;
}

bool Button::IsEnabled() const
{
    return m_isEnabled;
}

bool Button::CheckMouseOver() const
{
    float mouseX = GetGameInput()->GetMouseX();
    float mouseY = GetGameInput()->GetMouseY();

    return m_posX <= mouseX &&
        mouseX < m_posX + m_width &&
        m_posY <= mouseY &&
        mouseY < m_posY + m_height;
}