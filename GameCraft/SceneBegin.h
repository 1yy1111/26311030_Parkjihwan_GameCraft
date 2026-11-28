#pragma once
#include "GameScene.h"
#include "Button.h"
#include "SettingsMenu.h"

class SceneBegin : public GameScene
{
public:
    int Init() override;
    void Destroy() override;
    int Update() override;
    int Render() override;

private:
    int m_txTitle{ -1 };

    Button m_startButton{};
    Button m_menuButton{};
    Button m_exitButton{};

    SettingsMenu m_settingsMenu{};
};