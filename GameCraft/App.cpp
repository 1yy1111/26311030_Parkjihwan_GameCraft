#include "App.h"
#include "GameInput.h"
#include "GameScene.h"
#include "SceneBegin.h"
#include "ScenePlay.h"
#include "SceneResult.h"
#include <Windows.h>

App* g_pApp{ nullptr };

App::App()
{
    g_pApp = this;

    m_pGameInput = new GameInput;

    m_sceneList.push_back(new SceneBegin);
    m_sceneList.push_back(new ScenePlay);
    m_sceneList.push_back(new SceneResult);
}

App::~App()
{
    Destroy();

    if (this == g_pApp)
    {
        g_pApp = nullptr;
    }
}

int App::Init()
{
    // 그래픽 엔진 초기화
    if (0 > m_graphicEngine.Init(m_gameWin))
    {
        return -1;
    }

    m_graphicEngine.SetColor(0xFF006699);

    // 리소스 초기화
    if (0 > m_resourceManager.Init())
    {
        return -2;
    }

    // 게임 시간 초기화
    m_gameTime.Init();

    // 입력 관리자 초기화
    if (0 > m_pGameInput->Init())
    {
        return -3;
    }

    // 시작 Scene 설정 및 초기화
    m_pGameScene = m_sceneList[m_sceneCurrent];

    if (0 > m_pGameScene->Init())
    {
        return -4;
    }

    return 0;
}

void App::Destroy()
{
    // 현재 Scene 해제
    if (nullptr != m_pGameScene)
    {
        m_pGameScene->Destroy();
        m_pGameScene = nullptr;
    }

    // 전체 Scene 객체 해제
    for (GameScene* pScene : m_sceneList)
    {
        delete pScene;
    }

    m_sceneList.clear();

    // 입력 관리자 해제
    if (nullptr != m_pGameInput)
    {
        delete m_pGameInput;
        m_pGameInput = nullptr;
    }

    // 리소스 해제
    m_resourceManager.Destroy();

    // 그래픽 엔진 해제
    m_graphicEngine.Destroy();
}

int App::Update()
{
    // Scene 전환
    if (m_sceneChanged)
    {
        m_pGameScene->Destroy();

        m_sceneChanged = false;
        m_sceneCurrent = m_sceneNext;
        m_pGameScene = m_sceneList[m_sceneCurrent];

        if (0 > m_pGameScene->Init())
        {
            return -1;
        }
    }

    // 게임 시간 갱신
    m_gameTime.Update();

    // 입력 갱신
    if (0 > m_pGameInput->Update())
    {
        return -1;
    }

    // 현재 Scene 갱신
    if (0 > m_pGameScene->Update())
    {
        return -1;
    }

    return 0;
}

int App::Render()
{
    return m_pGameScene->Render();
}

int App::Run()
{
    return m_graphicEngine.Run();
}

void App::RequestExit()
{
    PostMessage(g2_GetHwnd(), WM_CLOSE, 0, 0);
}

void App::ChangeScene(GAME_PHASE nextScene)
{
    m_sceneChanged = true;
    m_sceneNext = nextScene;
}

long long App::GetDeltaTime() const
{
    return m_gameTime.GetDeltaTime();
}

float App::GetDeltaSeconds() const
{
    return m_gameTime.GetDeltaSeconds();
}

void App::SetFinalScore(int score)
{
    m_finalScore = score;
}

int App::GetFinalScore() const
{
    return m_finalScore;
}

ResourceManager& App::GetResourceManager()
{
    return m_resourceManager;
}

const ResourceManager& App::GetResourceManager() const
{
    return m_resourceManager;
}