#include "BowlingBall.h"
#include "App.h"
#include <glc2d.h>
#include <algorithm>

namespace
{
    // 스프라이트 시트
    constexpr int BALL_FRAME_WIDTH{ 256 };
    constexpr int BALL_FRAME_HEIGHT{ 256 };
    constexpr int BALL_FRAME_COUNT{ 8 };

    // 애니메이션 간격 (ms)
    constexpr long long BALL_ANIM_INTERVAL{ 120 };
    constexpr long long DESTROY_ANIM_INTERVAL{ 60 };

    // 볼링공 이동 범위
    constexpr float BALL_START_Y{ 160.0f };
    constexpr float BALL_END_Y{ 600.0f };

    // 볼링공 크기
    constexpr float BALL_MIN_SCALE{ 0.1f };
    constexpr float BALL_MAX_SCALE{ 0.6f };
}

int BowlingBall::Init()
{
    if (0 > m_txBall || 0 > m_txDestroy)
    {
        return -1;
    }

    BowlingBall::Reset();

    m_frameIndex = 0;
    m_animTimer = 0;

    m_state = BallState::Rolling;

    return 0;
}

void BowlingBall::Destroy()
{
}

void BowlingBall::Reset()
{
    m_posX = g2_GetScnW() / 2.0f;
    m_posY = BALL_START_Y;

    m_scale = BALL_MIN_SCALE * m_sizeMultiplier;
    m_bounceHeight = 0.0f;
}

int BowlingBall::Update()
{
    long long deltaTime = g_pApp->GetDeltaTime();

    switch (m_state)
    {
    case BallState::Rolling:
        UpdateRolling(deltaTime);
        break;

    case BallState::Destroying:
        UpdateDestroying(deltaTime);
        break;

    case BallState::Destroyed:
        break;
    }

    return 0;
}

void BowlingBall::UpdateRolling(long long deltaTime)
{
    // 굴러가기 애니메이션
    m_animTimer += deltaTime;

    while (BALL_ANIM_INTERVAL <= m_animTimer)
    {
        m_frameIndex = (m_frameIndex + 1) % BALL_FRAME_COUNT;
        m_animTimer -= BALL_ANIM_INTERVAL;
    }

    // 이동 진행도 계산
    float progress
    {
        (m_posY - BALL_START_Y) / (BALL_END_Y - BALL_START_Y)
    };

    progress = std::clamp(progress, 0.0f, 1.0f);

    // 이동 속도 계산
    float currentSpeed{ m_speed * (1.0f + progress * 0.25f) };

    m_posY += currentSpeed * (deltaTime / 1000.0f);

    // 이동 후 진행도 갱신
    progress = (m_posY - BALL_START_Y)
        / (BALL_END_Y - BALL_START_Y);

    progress = std::clamp(progress, 0.0f, 1.0f);

    // 원근감에 따른 크기 변화
    m_scale = (BALL_MIN_SCALE
        + (BALL_MAX_SCALE - BALL_MIN_SCALE) * progress)
        * m_sizeMultiplier;

    // 공 종류별 이동 패턴
    UpdateMovement(progress);
}

void BowlingBall::UpdateDestroying(long long deltaTime)
{
    m_animTimer += deltaTime;

    while (DESTROY_ANIM_INTERVAL <= m_animTimer)
    {
        ++m_frameIndex;
        m_animTimer -= DESTROY_ANIM_INTERVAL;

        if (BALL_FRAME_COUNT <= m_frameIndex)
        {
            m_state = BallState::Destroyed;
            return;
        }
    }
}

int BowlingBall::Render()
{
    if (BallState::Destroyed == m_state)
    {
        return 0;
    }

    RECT source
    {
        m_frameIndex * BALL_FRAME_WIDTH,
        0,
        (m_frameIndex + 1) * BALL_FRAME_WIDTH,
        BALL_FRAME_HEIGHT
    };

    float width{ BALL_FRAME_WIDTH * m_scale };
    float height{ BALL_FRAME_HEIGHT * m_scale };

    VEC2 position
    {
        m_posX - width / 2.0f,
        GetRenderY() - height / 2.0f
    };

    VEC2 scale{ m_scale, m_scale };

    int texture
    {
        BallState::Destroying == m_state
        ? m_txDestroy : m_txBall
    };

    g2_Draw2D(texture, &source, &position, &scale);

    return 0;
}

void BowlingBall::SetTextures(int rollTexture, int destroyTexture)
{
    m_txBall = rollTexture;
    m_txDestroy = destroyTexture;
}

void BowlingBall::StartDestroy()
{
    if (!IsRolling())
    {
        return;
    }

    m_state = BallState::Destroying;

    m_frameIndex = 0;
    m_animTimer = 0;
}

bool BowlingBall::IsRolling() const
{
    return BallState::Rolling == m_state;
}

bool BowlingBall::IsDestroyed() const
{
    return BallState::Destroyed == m_state;
}

bool BowlingBall::IsOutOfScreen() const
{
    return BALL_END_Y <= m_posY;
}

float BowlingBall::GetRenderY() const
{
    return m_posY - m_bounceHeight;
}

float BowlingBall::GetBounceHeight() const
{
    return m_bounceHeight;
}