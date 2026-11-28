#if defined(_DEBUG)
#if defined(_M_X64)
#pragma comment(lib, "glc2d_x64_debug.lib")
#elif defined(_M_IX86)
#pragma comment(lib, "glc2d_win32_debug.lib")
#endif
#else
#if defined(_M_X64)
#pragma comment(lib, "glc2d_x64_release.lib")
#elif defined(_M_IX86)
#pragma comment(lib, "glc2d_win32_release.lib")
#endif
#endif

#include "GraphicEngine.h"
#include "App.h"

int GraphicEngine::Init(const GAME_WINDOW& gameWindow)
{
    // SDK 초기화
    if (0 > g2_InitSdk())
    {
        return -1;
    }

    // 업데이트 및 렌더링 함수 등록
    g2_SetFrameMove(GraphicEngine::Update);
    g2_SetRender(GraphicEngine::Render);

    // 게임 윈도우 생성
    if (0 > g2_CreateWin(
        gameWindow.x,
        gameWindow.y,
        gameWindow.scnW,
        gameWindow.scnH,
        gameWindow.name.c_str(),
        gameWindow.bWindowed,
        gameWindow.scnScale))
    {
        return -1;
    }

    m_isInitialized = true;

    return 0;
}

void GraphicEngine::Destroy()
{
    if (!m_isInitialized)
    {
        return;
    }

    g2_DestroyWin();

    m_isInitialized = false;
}

int GraphicEngine::Run()
{
    if (!m_isInitialized)
    {
        return -1;
    }

    return g2_Run();
}

int GraphicEngine::Update()
{
    return g_pApp->Update();
}

int GraphicEngine::Render()
{
    return g_pApp->Render();
}

void GraphicEngine::SetColor(unsigned long color)
{
    g2_SetClearColor(color);
}