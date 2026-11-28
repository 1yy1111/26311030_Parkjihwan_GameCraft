#include "ScenePlay.h"
#include "CollisionManager.h"
#include "App.h"
#include "GameInput.h"
#include "SpeedBuff.h"
#include "InvincibleBuff.h"

#include <algorithm>
#include <glc2d.h>
#include <iterator>

int ScenePlay::Init()
{
    // 게임 상태 초기화
    m_survivalTime = 0.0f;
    m_score = 0;

    m_isCollision = false;
    m_collisionTimer = 0.0f;
    m_isPaused = false;

    m_balls.clear();
    m_items.clear();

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

    // 텍스처 가져오기
    m_txStraightBall = textureManager.Get(TextureType::StraightBallRoll);
    m_txCurveBall = textureManager.Get(TextureType::CurveBallRoll);

    m_txSpeedItem = textureManager.Get(TextureType::SpeedItem);
    m_txInvincibleItem = textureManager.Get(TextureType::InvincibleItem);
    m_txGunItem = textureManager.Get(TextureType::GunItem);

    // 폰트 가져오기
    m_scoreFont = fontManager.Get(FontType::Score);

    if (0 > m_txStraightBall || 0 > m_txCurveBall ||
        0 > m_txSpeedItem || 0 > m_txInvincibleItem ||
        0 > m_txGunItem || 0 > m_scoreFont)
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

    m_txStraightBall = -1;
    m_txCurveBall = -1;

    m_txSpeedItem = -1;
    m_txInvincibleItem = -1;
    m_txGunItem = -1;

    m_scoreFont = -1;

    GameScene::Destroy();
}

int ScenePlay::Update()
{
    // ESC로 일시정지 및 재개
    if (!m_isCollision && GetGameInput()->IsEscPressed())
    {
        m_isPaused = !m_isPaused;
    }

    if (m_isPaused)
    {
        return 0;
    }

    float deltaTime
    {
        g_pApp->GetDeltaTime() / 1000.0f
    };

    // 충돌 후 결과 화면 전환
    if (m_isCollision)
    {
        m_collisionTimer += deltaTime;

        if (m_collisionTimer >= 0.5f)
        {
            g_pApp->ChangeScene(SCENE_RESULT);
        }

        return 0;
    }

    m_survivalTime += deltaTime;
    m_score = static_cast<int>(m_survivalTime);

    // 아이템 효과 지속시간 갱신    
    if (0 > m_player.Update())
    {
        return -1;
    }

    // 생성 타이머 갱신
    m_spawnManager.Update(deltaTime, m_survivalTime);

    // 처음 10초는 공 하나씩 생성
    if (m_survivalTime < 10.0f)
    {
        if (m_balls.empty())
        {
            if (0 > SpawnBall())
            {
                return -1;
            }
        }

        m_spawnManager.ResetSpawnTimer();
    }
    else if (m_spawnManager.CanSpawn())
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
    m_player.Render();

    g2_FontDrawText(
        m_scoreFont,
        { 25, 20 },
        0xFFFFE7B0,
        "SCORE %03d",
        m_score
    );

    const BuffManager& buffManager = m_player.GetBuffManager();

    // 속도 증가 UI
    if (buffManager.HasBuff(BuffType::Speed))
    {
        VEC2 itemPos{ 925.0f, 20.0f };
        VEC2 itemScale{ 0.5f, 0.5f };

        g2_Draw2D(m_txSpeedItem, nullptr, &itemPos, &itemScale);

        g2_FontDrawText(
            m_scoreFont,
            { 925, 90 },
            0xFFFFFFFF,
            "%.1fs",
            buffManager.GetRemainingTime(BuffType::Speed)
        );
    }

    // 무적 UI
    if (buffManager.HasBuff(BuffType::Invincible))
    {
        VEC2 itemPos{ 835.0f, 20.0f };
        VEC2 itemScale{ 0.5f, 0.5f };

        g2_Draw2D(m_txInvincibleItem, nullptr, &itemPos, &itemScale);

        g2_FontDrawText(
            m_scoreFont,
            { 835, 90 },
            0xFFFFD700,
            "%.1fs",
            buffManager.GetRemainingTime(BuffType::Invincible)
        );
    }

    // 총 UI
    if (m_player.GetGun().CanShoot())
    {
        VEC2 itemPos{ 745.0f, 20.0f };
        VEC2 itemScale{ 0.5f, 0.5f };

        g2_Draw2D(m_txGunItem, nullptr, &itemPos, &itemScale);

        g2_FontDrawText(
            m_scoreFont,
            { 745, 90 },
            0xFFFFFFFF,
            "AMMO %d",
            m_player.GetGun().GetAmmo()
        );
    }

    // 일시정지 UI
    if (m_isPaused)
    {
        RECT panelSource{ 0, 0, 1, 1 };
        VEC2 panelPos{ 262.0f, 190.0f };
        VEC2 panelScale{ 500.0f, 220.0f };

        g2_Draw2D(
            m_txBg,
            &panelSource,
            &panelPos,
            &panelScale,
            nullptr,
            0.0f,
            0xD9101827,
            true
        );

        g2_FontDrawText(
            m_font,
            { 425, 240 },
            0xFFFFE7B0,
            "PAUSED"
        );

        g2_FontDrawText(
            m_font,
            { 310, 330 },
            0xFFFFFFFF,
            "PRESS ESC TO RESUME"
        );
    }

    return 0;
}

int ScenePlay::SpawnBall()
{
    std::unique_ptr<BowlingBall> ball
        = m_spawnManager.CreateBall(
            m_survivalTime,
            m_txStraightBall,
            m_txCurveBall
        );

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

            g_pApp->SetFinalScore(m_score);

            const SoundManager& soundManager = g_pApp->GetResourceManager().GetSoundManager();

            soundManager.Stop(SoundType::BGM);
            soundManager.Play(SoundType::GameOver);

            return 0;
        }
    }

    m_balls.erase(
        std::remove_if(
            m_balls.begin(),
            m_balls.end(),
            [](const std::unique_ptr<BowlingBall>& ball)
            {
                return ball->IsOutOfScreen();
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

    case ItemType::Gun:
        item->SetTexture(m_txGunItem);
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
                        m_player.GetBuffManager().AddBuff(std::make_unique<InvincibleBuff>());
                        break;

                    case ItemType::Gun:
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

    const SoundManager& soundManager = g_pApp->GetResourceManager().GetSoundManager();

    soundManager.Play(SoundType::GunShoot);

    float mouseX = GetGameInput()->GetMouseX();
    float mouseY = GetGameInput()->GetMouseY();

    for (auto iter = m_balls.rbegin(); iter != m_balls.rend(); ++iter)
    {
        if (CollisionManager::CheckMouseBall(mouseX, mouseY, **iter))
        {
            m_balls.erase(std::prev(iter.base()));
            break;
        }
    }
}