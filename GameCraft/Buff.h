#pragma once

enum class BuffType
{
	Speed,
	Invincible
};

class Buff
{
public:
	explicit Buff(float duration);
	virtual ~Buff() = default;

	virtual BuffType GetType() const = 0;
	virtual float GetSpeedMultiplier() const;

	void Update(float deltaTime);
	void Reset();

	bool IsExpired() const;
	float GetRemainingTime() const;

private:
	float m_duration{};
	float m_remainingTime{};
};

