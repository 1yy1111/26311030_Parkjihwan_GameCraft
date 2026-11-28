#pragma once
#include <memory>

class BowlingBall;
class Item;
class TextureManager;

class SpawnManager
{
public:
    void Init();
    void Update(float deltaTime, float survivalTime);

    // 볼링공 생성
    bool CanSpawn() const;
    void ResetSpawnTimer();

    std::unique_ptr<BowlingBall> CreateBall(float survivalTime, const TextureManager& textureManager);

    // 아이템 생성
    bool CanSpawnItem() const;
    void ResetItemSpawnTimer();

    std::unique_ptr<Item> CreateItem();

private:
    void UpdateSpawnInterval();
    void UpdateItemSpawn(float deltaTime);

private:
    // 볼링공 생성
    float m_spawnTimer{};
    float m_spawnInterval{ 1.0f };
    float m_survivalTime{};

    // 아이템 생성
    float m_itemSpawnTimer{};
    bool m_canSpawnItem{};
};