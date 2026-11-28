#pragma once
#include <vector>
#include "GameTime.h"
#include "GraphicEngine.h"
#include "GameScene.h"
#include "ResourceManager.h"

class GameInput;

class App
{
public:
    App();
    virtual ~App();

    int Init();
    void Destroy();

    int Update();
    int Render();

    int Run();
    void RequestExit();

    void ChangeScene(GAME_PHASE nextScene);

    long long GetDeltaTime() const;
    float GetDeltaSeconds() const;

    void SetFinalScore(int score);
    int GetFinalScore() const;

    ResourceManager& GetResourceManager();
    const ResourceManager& GetResourceManager() const;

protected:
    GraphicEngine::GAME_WINDOW m_gameWin
    {
        120, 50,
        1024, 600,
        "Last Pin",
        true,
        1.0f
    };

    GraphicEngine m_graphicEngine{};
    ResourceManager m_resourceManager{};
    GameTime m_gameTime{};

    GameInput* m_pGameInput{};

    std::vector<GameScene*> m_sceneList{};
    GameScene* m_pGameScene{};

    bool m_sceneChanged{};

    GAME_PHASE m_sceneCurrent{ SCENE_BEGIN };
    GAME_PHASE m_sceneNext{ SCENE_BEGIN };

    int m_finalScore{};
};

extern App* g_pApp;