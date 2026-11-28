#pragma once
#include "GameObject.h"

enum class BallState
{
    Rolling,
    Destroying,
    Destroyed
};

class BowlingBall : public GameObject
{
public:
    int Init() override;
    void Destroy() override;
    int Update() override;
    int Render() override;

    void SetTextures(int rollTexture, int destroyTexture);

    void StartDestroy();

    bool IsRolling() const;
    bool IsDestroyed() const;
    bool IsOutOfScreen() const;

    float GetRenderY() const;
    float GetBounceHeight() const;

protected:
    virtual void UpdateMovement(float progress) = 0;
    virtual void Reset();

    float m_speed{ 240.0f };
    float m_sizeMultiplier{ 1.0f };
    float m_bounceHeight{};

private:
    void UpdateRolling(long long deltaTime);
    void UpdateDestroying(long long deltaTime);

private:
    int m_txBall{ -1 };
    int m_txDestroy{ -1 };

    int m_frameIndex{};
    long long m_animTimer{};

    BallState m_state{ BallState::Rolling };
};