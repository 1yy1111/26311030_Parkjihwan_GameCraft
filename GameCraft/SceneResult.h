#pragma once
#include "GameScene.h"
#include "Button.h"

class SceneResult : public GameScene
{
public:
    int Init() override;
    void Destroy() override;
    int Update() override;
    int Render() override;

private:
    Button m_restartButton{};
    Button m_titleButton{};
    Button m_exitButton{};

    int m_txPanel{ -1 };
    int m_scoreFont{ -1 };
    int m_resultTitleFont{ -1 };

    int m_finalScore{};
};