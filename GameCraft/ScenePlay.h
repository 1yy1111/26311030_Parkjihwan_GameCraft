#pragma once
#include "GameScene.h"
#include "Player.h"
#include "SpawnManager.h"
#include "BowlingBall.h"
#include "Item.h"
#include "ShootEffect.h"
#include "GameHUD.h"
#include "PauseMenu.h"
#include <vector>
#include <memory>

class ScenePlay : public GameScene
{
public:
    int Init() override;
    void Destroy() override;
    int Update() override;
    int Render() override;

private:
    int SpawnBall();
    int UpdateBalls();
    void RenderBalls();

    int SpawnItem();
    int UpdateItems();
    void RenderItems();

    void HandleShoot();
    void HandlePause();

private:
    Player m_player{};
    SpawnManager m_spawnManager{};
    ShootEffect m_shootEffect{};
    GameHUD m_gameHUD{};
    PauseMenu m_pauseMenu{};

    std::vector<std::unique_ptr<BowlingBall>> m_balls{};
    std::vector<std::unique_ptr<Item>> m_items{};

    int m_txSpeedItem{ -1 };
    int m_txInvincibleItem{ -1 };
    int m_txAmmoItem{ -1 };

    bool m_isCollision{};
    float m_collisionTimer{};

    float m_survivalTime{};
    int m_score{};
};