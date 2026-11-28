#include "ScenePlay.h"
#include "CollisionManager.h"
#include "App.h"
#include "GameInput.h"
#include "SpeedBuff.h"

#include <algorithm>
#include <glc2d.h>
#include <utility>

namespace
{
    constexpr float SHOOT_OFFSET_Y{ 85.0f };
}

int ScenePlay::Init()
{
    // 게임 상태 초기화
    m_survivalTime = 0.0f;
    m_score = 0;

    m_isCollision = false;
    m_collisionTimer = 0.0f;

    m_balls.clear();
    m_items.clear();

    m_shootEffect.Reset();

    // Scene 및 플레이어 초기화
    if (0 > GameScene::Init())
    {
        return -1;
    }

    if (0 > m_player.Init())
    {
        return -1;
    }

    const ResourceManager& resourceManager = g_pApp->GetResourceManager();

    const TextureManager& textureManager = resourceManager.GetTextureManager();
    const SoundManager& soundManager = resourceManager.GetSoundManager();
    const FontManager& fontManager = resourceManager.GetFontManager();

    // 필드 아이템 텍스처
    m_txSpeedItem = textureManager.Get(TextureType::SpeedItem);
    m_txInvincibleItem = textureManager.Get(TextureType::InvincibleItem);
    m_txAmmoItem = textureManager.Get(TextureType::AmmoItem);

    if (0 > m_txSpeedItem ||
        0 > m_txInvincibleItem ||
        0 > m_txAmmoItem)
    {
        return -1;
    }

    // HUD 초기화
    if (0 > m_gameHUD.Init(textureManager, fontManager))
    {
        return -1;
    }

    // 일시정지 메뉴 초기화
    if (0 > m_pauseMenu.Init(textureManager, fontManager))
    {
        return -1;
    }

    // 생성 관리자 초기화
    m_spawnManager.Init();

    // 첫 번째 볼링공 생성
    if (0 > SpawnBall())
    {
        return -1;
    }

    // BGM 재생
    if (!soundManager.IsPlaying(SoundType::BGM))
    {
        soundManager.Play(SoundType::BGM, true);
    }

    return 0;
}

void ScenePlay::Destroy()
{
    m_balls.clear();
    m_items.clear();

    m_player.Destroy();
    m_shootEffect.Reset();
    m_gameHUD.Destroy();
    m_pauseMenu.Destroy();

    m_txSpeedItem = -1;
    m_txInvincibleItem = -1;
    m_txAmmoItem = -1;

    GameScene::Destroy();
}

int ScenePlay::Update()
{
    // 일시정지 상태에서는 메뉴만 업데이트
    if (m_pauseMenu.IsOpen())
    {
        HandlePause();

        return 0;
    }

    // ESC로 일시정지
    if (!m_isCollision && GetGameInput()->IsEscPressed())
    {
        m_pauseMenu.Open();

        return 0;
    }

    float deltaTime{ g_pApp->GetDeltaTime() / 1000.0f };

    m_shootEffect.Update(deltaTime);

    // 충돌 후 피격 애니메이션 및 결과 화면 전환
    if (m_isCollision)
    {
        m_collisionTimer += deltaTime;

        m_player.UpdateHit(deltaTime);

        if (m_collisionTimer >= 0.5f)
        {
            g_pApp->ChangeScene(SCENE_RESULT);
        }

        return 0;
    }

    // 생존 시간 및 점수 갱신
    m_survivalTime += deltaTime;
    m_score = static_cast<int>(m_survivalTime);

    // 플레이어 업데이트
    if (0 > m_player.Update())
    {
        return -1;
    }

    // 생성 타이머 갱신
    m_spawnManager.Update(deltaTime, m_survivalTime);

    // 볼링공 생성
    if (m_spawnManager.CanSpawn())
    {
        if (0 > SpawnBall())
        {
            return -1;
        }

        m_spawnManager.ResetSpawnTimer();
    }

    // 아이템 생성
    if (m_spawnManager.CanSpawnItem())
    {
        if (0 > SpawnItem())
        {
            return -1;
        }

        m_spawnManager.ResetItemSpawnTimer();
    }

    // 사격 처리
    HandleShoot();

    // 공 업데이트 및 충돌 처리
    if (0 > UpdateBalls())
    {
        return -1;
    }

    // 아이템 업데이트 및 충돌 처리
    if (!m_isCollision && 0 > UpdateItems())
    {
        return -1;
    }

    return 0;
}

int ScenePlay::Render()
{
    if (0 > GameScene::Render())
    {
        return -1;
    }

    RenderBalls();
    RenderItems();

    m_shootEffect.Render(m_txBg);

    m_player.Render();

    // 점수 및 아이템 UI
    m_gameHUD.Render(m_score, m_player);

    // 일시정지 메뉴
    if (m_pauseMenu.IsOpen())
    {
        // 게임 화면 어둡게 처리
        RECT source{ 0, 0, 1, 1 };

        VEC2 position{ 0.0f, 0.0f };

        VEC2 scale
        {
            static_cast<float>(g2_GetScnW()),
            static_cast<float>(g2_GetScnH())
        };

        g2_Draw2D(m_txBg, &source, &position, &scale,
            nullptr, 0.0f, 0x80000000, true);

        m_pauseMenu.Render();
    }

    return 0;
}

int ScenePlay::SpawnBall()
{
    const TextureManager& textureManager = g_pApp->GetResourceManager().GetTextureManager();

    std::unique_ptr<BowlingBall> ball = m_spawnManager.CreateBall(m_survivalTime, textureManager);

    if (!ball)
    {
        return -1;
    }

    if (0 > ball->Init())
    {
        return -1;
    }

    m_balls.push_back(std::move(ball));

    return 0;
}

int ScenePlay::UpdateBalls()
{
    for (auto& ball : m_balls)
    {
        if (0 > ball->Update())
        {
            return -1;
        }

        if (!m_player.GetBuffManager().HasBuff(BuffType::Invincible) &&
            CollisionManager::CheckPlayerBall(m_player, *ball))
        {
            m_isCollision = true;
            m_collisionTimer = 0.0f;

            // 플레이어 피격 애니메이션 시작
            m_player.StartHit(ball->GetPosX());

            g_pApp->SetFinalScore(m_score);

            const SoundManager& soundManager = g_pApp->GetResourceManager().GetSoundManager();

            soundManager.Stop(SoundType::BGM);
            soundManager.Play(SoundType::GameOver);

            return 0;
        }
    }

    // 화면 밖으로 이동하거나 파괴가 완료된 공 제거
    m_balls.erase(
        std::remove_if(
            m_balls.begin(),
            m_balls.end(),
            [](const std::unique_ptr<BowlingBall>& ball)
            {
                return ball->IsDestroyed() ||
                    (ball->IsRolling() && ball->IsOutOfScreen());
            }
        ),
        m_balls.end()
    );

    return 0;
}

void ScenePlay::RenderBalls()
{
    for (auto& ball : m_balls)
    {
        ball->Render();
    }
}

int ScenePlay::SpawnItem()
{
    std::unique_ptr<Item> item = m_spawnManager.CreateItem();

    if (!item)
    {
        return -1;
    }

    switch (item->GetType())
    {
    case ItemType::Speed:
        item->SetTexture(m_txSpeedItem);
        break;

    case ItemType::Invincible:
        item->SetTexture(m_txInvincibleItem);
        break;

    case ItemType::Ammo:
        item->SetTexture(m_txAmmoItem);
        break;

    default:
        return -1;
    }

    if (0 > item->Init())
    {
        return -1;
    }

    m_items.push_back(std::move(item));

    return 0;
}

int ScenePlay::UpdateItems()
{
    for (auto& item : m_items)
    {
        if (0 > item->Update())
        {
            return -1;
        }
    }

    m_items.erase(
        std::remove_if(
            m_items.begin(),
            m_items.end(),
            [this](const std::unique_ptr<Item>& item)
            {
                if (CollisionManager::CheckPlayerItem(m_player, *item))
                {
                    switch (item->GetType())
                    {
                    case ItemType::Speed:
                        m_player.GetBuffManager().AddBuff(std::make_unique<SpeedBuff>());
                        break;

                    case ItemType::Invincible:
                        m_player.ObtainInvincibleItem();
                        break;

                    case ItemType::Ammo:
                        m_player.GetGun().Reload();
                        break;

                    default:
                        break;
                    }

                    const SoundManager& soundManager = g_pApp->GetResourceManager().GetSoundManager();

                    soundManager.Play(SoundType::ItemPickup);

                    return true;
                }

                return item->IsOutOfScreen();
            }
        ),
        m_items.end()
    );

    return 0;
}

void ScenePlay::RenderItems()
{
    for (auto& item : m_items)
    {
        item->Render();
    }
}

void ScenePlay::HandleShoot()
{
    if (!GetGameInput()->IsShootPressed())
    {
        return;
    }

    if (!m_player.GetGun().Shoot())
    {
        return;
    }

    // 사격 이펙트
    m_shootEffect.Play(m_player.GetCenterX(), m_player.GetPosY() + SHOOT_OFFSET_Y);

    const SoundManager& soundManager = g_pApp->GetResourceManager().GetSoundManager();

    soundManager.Play(SoundType::GunShoot);

    bool isHit{};

    // 관통 사격
    for (auto& ball : m_balls)
    {
        if (CollisionManager::CheckShotBall(m_player, *ball))
        {
            ball->StartDestroy();

            isHit = true;
        }
    }

    if (isHit)
    {
        soundManager.Play(SoundType::BallDestroy);
    }
}

void ScenePlay::HandlePause()
{
    SoundManager& soundManager = g_pApp->GetResourceManager().GetSoundManager();

    PauseAction action = m_pauseMenu.Update(soundManager);

    switch (action)
    {
    case PauseAction::Resume:
        m_pauseMenu.Close();
        break;

    case PauseAction::Restart:
        m_pauseMenu.Close();
        g_pApp->ChangeScene(SCENE_PLAY);
        break;

    case PauseAction::Title:
        m_pauseMenu.Close();
        g_pApp->ChangeScene(SCENE_BEGIN);
        break;

    case PauseAction::None:
        break;
    }
}