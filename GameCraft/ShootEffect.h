#pragma once

class ShootEffect
{
public:
    void Reset();
    void Play(float x, float y);
    void Update(float deltaTime);
    void Render(int textureId) const;

private:
    float m_timer{};
    float m_posX{};
    float m_posY{};
};