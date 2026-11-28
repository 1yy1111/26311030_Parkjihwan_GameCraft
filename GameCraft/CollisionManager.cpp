#include "CollisionManager.h"
#include "Player.h"
#include "BowlingBall.h"
#include "Item.h"
#include <cmath>

namespace
{
    constexpr float COLLISION_MIN_Y{ 530.0f };
    constexpr float COLLISION_MAX_Y{ 590.0f };

    constexpr float PLAYER_WIDTH{ 256.0f };
    constexpr float PLAYER_HIT_RADIUS{ 18.0f };
    constexpr float PLAYER_HIT_HEIGHT{ 90.0f };

    constexpr float BALL_FRAME_WIDTH{ 256.0f };
    constexpr float BALL_HIT_RATIO{ 0.4f };
}

bool CollisionManager::CheckPlayerBall(const Player& player, const BowlingBall& ball)
{
    if (!ball.IsRolling())
    {
        return false;
    }

    // 레인 위의 위치를 기준으로 충돌 범위 검사
    float ballY = ball.GetPosY();

    if (ballY < COLLISION_MIN_Y ||
        COLLISION_MAX_Y < ballY)
    {
        return false;
    }

    // 공이 핀보다 높게 뛰어오르면 충돌하지 않음
    if (PLAYER_HIT_HEIGHT <= ball.GetBounceHeight())
    {
        return false;
    }

    // 플레이어 중심 좌표
    float playerCenterX
    {
        player.GetPosX() +
        PLAYER_WIDTH * player.GetScale() / 2.0f
    };

    float ballCenterX = ball.GetPosX();

    // 공 크기에 따른 충돌 반지름
    float ballRadius
    {
        BALL_FRAME_WIDTH * ball.GetScale() * BALL_HIT_RATIO
    };

    float distanceX = std::fabs(playerCenterX - ballCenterX);

    return distanceX <= (PLAYER_HIT_RADIUS + ballRadius);
}

bool CollisionManager::CheckPlayerItem(const Player& player, const Item& item)
{
    constexpr float ITEM_COLLISION_MIN_Y{ 530.0f };
    constexpr float ITEM_COLLISION_MAX_Y{ 590.0f };

    constexpr float PLAYER_WIDTH{ 256.0f };
    constexpr float PLAYER_HIT_RADIUS{ 25.0f };
    constexpr float ITEM_HIT_RADIUS{ 35.0f };

    float itemY = item.GetPosY();

    if (itemY < ITEM_COLLISION_MIN_Y ||
        ITEM_COLLISION_MAX_Y < itemY)
    {
        return false;
    }

    float playerCenterX
    {
        player.GetPosX() +
        PLAYER_WIDTH * player.GetScale() / 2.0f
    };

    float itemCenterX = item.GetPosX();

    float distanceX = std::fabs(playerCenterX - itemCenterX);

    return distanceX <= (PLAYER_HIT_RADIUS + ITEM_HIT_RADIUS);
}

bool CollisionManager::CheckMouseBall(float mouseX, float mouseY, const BowlingBall& ball)
{
    if (!ball.IsRolling())
    {
        return false;
    }

    // 화면에 출력되는 공의 중심 좌표 기준
    float dx{ mouseX - ball.GetPosX() };
    float dy{ mouseY - ball.GetRenderY() };

    float radius
    {
        BALL_FRAME_WIDTH * ball.GetScale() * BALL_HIT_RATIO
    };

    return dx * dx + dy * dy <= radius * radius;
}