#include "CollisionManager.h"
#include "Player.h"
#include "BowlingBall.h"
#include "Item.h"
#include <cmath>

namespace
{
    // 플레이어 충돌 구간
    constexpr float COLLISION_MIN_Y{ 530.0f };
    constexpr float COLLISION_MAX_Y{ 590.0f };

    // 플레이어 충돌 범위
    constexpr float PLAYER_HIT_RADIUS{ 18.0f };
    constexpr float PLAYER_HIT_HEIGHT{ 90.0f };

    // 볼링공 충돌 범위
    constexpr float BALL_FRAME_WIDTH{ 256.0f };
    constexpr float BALL_HIT_RATIO{ 0.4f };

    // 아이템 충돌 범위
    constexpr float ITEM_PLAYER_HIT_RADIUS{ 25.0f };
    constexpr float ITEM_HIT_RADIUS{ 35.0f };

    // 사격 범위
    constexpr float SHOT_HALF_WIDTH{ 20.0f };
}

bool CollisionManager::CheckPlayerBall(const Player& player, const BowlingBall& ball)
{
    if (!ball.IsRolling())
    {
        return false;
    }

    float ballY = ball.GetPosY();

    if (ballY < COLLISION_MIN_Y ||
        COLLISION_MAX_Y < ballY)
    {
        return false;
    }

    // 핀 머리 위로 통과하는 바운스볼
    if (PLAYER_HIT_HEIGHT <= ball.GetBounceHeight())
    {
        return false;
    }

    float playerCenterX = player.GetCenterX();
    float ballCenterX = ball.GetPosX();

    float ballRadius
    {
        BALL_FRAME_WIDTH * ball.GetScale() * BALL_HIT_RATIO
    };

    float distanceX = std::fabs(playerCenterX - ballCenterX);

    return distanceX <= (PLAYER_HIT_RADIUS + ballRadius);
}

bool CollisionManager::CheckPlayerItem(const Player& player, const Item& item)
{
    float itemY = item.GetPosY();

    if (itemY < COLLISION_MIN_Y ||
        COLLISION_MAX_Y < itemY)
    {
        return false;
    }

    float playerCenterX = player.GetCenterX();
    float itemCenterX = item.GetPosX();

    float distanceX = std::fabs(playerCenterX - itemCenterX);

    return distanceX <= (ITEM_PLAYER_HIT_RADIUS + ITEM_HIT_RADIUS);
}

bool CollisionManager::CheckShotBall(const Player& player, const BowlingBall& ball)
{
    if (!ball.IsRolling())
    {
        return false;
    }

    // 플레이어 뒤쪽에 있는 공은 제외
    if (COLLISION_MAX_Y < ball.GetPosY())
    {
        return false;
    }

    float playerCenterX = player.GetCenterX();
    float ballCenterX = ball.GetPosX();

    float ballRadius
    {
        BALL_FRAME_WIDTH * ball.GetScale() * BALL_HIT_RATIO
    };

    float distanceX = std::fabs(playerCenterX - ballCenterX);

    return distanceX <= (SHOT_HALF_WIDTH + ballRadius);
}