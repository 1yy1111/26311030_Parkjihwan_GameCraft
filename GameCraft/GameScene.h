#pragma once
#include <glc2d.h>

enum GAME_PHASE : int
{
    SCENE_BEGIN = 0,
    SCENE_PLAY,
    SCENE_RESULT,
};

class GameScene
{
public:
    virtual ~GameScene() = default;

    virtual int Init();
    virtual void Destroy();
    virtual int Update();
    virtual int Render();

protected:
    int m_txBg{ -1 };
    int m_font{ -1 };

private:
    VEC2 m_bgScale{ 1.0f, 1.0f };
};