#include "GameInput.h"

static GameInput* g_input{ nullptr };

GameInput* GetGameInput()
{
    return g_input;
}

int GameInput::Init()
{
    g_input = this;

    m_moveLeft = false;
    m_moveRight = false;

    m_shootPressed = false;
    m_interactPressed = false;

    m_enterPressed = false;
    m_escPressed = false;

    return 0;
}

int GameInput::Update()
{
    const KEYCODE* key = g2_GetKeyboard();

    // 좌우 이동
    m_moveLeft =
        (EINPUT_DOWN == key[VK_LEFT] || EINPUT_PRESS == key[VK_LEFT]) ||
        (EINPUT_DOWN == key['A'] || EINPUT_PRESS == key['A']);

    m_moveRight =
        (EINPUT_DOWN == key[VK_RIGHT] || EINPUT_PRESS == key[VK_RIGHT]) ||
        (EINPUT_DOWN == key['D'] || EINPUT_PRESS == key['D']);

    // 총 발사
    m_shootPressed = (EINPUT_DOWN == key[VK_SPACE]);

    // 상호작용 및 아이템 사용
    m_interactPressed = (EINPUT_DOWN == key['S']);

    // 게임 시작 및 일시정지
    m_enterPressed = (EINPUT_DOWN == key[VK_RETURN]);
    m_escPressed = (EINPUT_DOWN == key[VK_ESCAPE]);

    return 0;
}

bool GameInput::IsMoveLeft() const
{
    return m_moveLeft;
}

bool GameInput::IsMoveRight() const
{
    return m_moveRight;
}

bool GameInput::IsShootPressed() const
{
    return m_shootPressed;
}

bool GameInput::IsInteractPressed() const
{
    return m_interactPressed;
}

bool GameInput::IsEnterPressed() const
{
    return m_enterPressed;
}

bool GameInput::IsEscPressed() const
{
    return m_escPressed;
}

int GameInput::GetKeyState(KEYCODE keyCode) const
{
    auto keys = g2_GetKeyboard();

    return keys[keyCode];
}

int GameInput::GetMouseEvent(int nMouse) const
{
    return g2_GetMouseEvent(nMouse);
}

float GameInput::GetMouseX() const
{
    return static_cast<float>(g2_GetMouseX());
}

float GameInput::GetMouseY() const
{
    return static_cast<float>(g2_GetMouseY());
}