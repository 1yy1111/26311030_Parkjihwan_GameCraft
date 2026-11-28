#include "SpawnManager.h"
#include "BowlingBall.h"
#include "StraightBall.h"
#include "CurveBall.h"
#include "TextureManager.h"
#include "Item.h"
#include <random>

namespace
{
    std::mt19937 randomEngine{ std::random_device{}() };
}

void SpawnManager::Init()
{
    m_spawnTimer = 0.0f;
    m_survivalTime = 0.0f;

    m_itemSpawnTimer = 0.0f;
    m_itemSpawnInterval = 12.0f;

    UpdateSpawnInterval();
}

void SpawnManager::Update(float deltaTime, float survivalTime)
{
    m_spawnTimer += deltaTime;
    m_survivalTime = survivalTime;

    m_itemSpawnTimer += deltaTime;
}

bool SpawnManager::CanSpawn() const
{
    return m_spawnInterval <= m_spawnTimer;
}

void SpawnManager::ResetSpawnTimer()
{
    m_spawnTimer = 0.0f;

    UpdateSpawnInterval();
}

void SpawnManager::UpdateSpawnInterval()
{
    float minInterval{};
    float maxInterval{};

    if (m_survivalTime < 10.0f)
    {
        minInterval = 0.9f;
        maxInterval = 1.3f;
    }
    else if (m_survivalTime < 30.0f)
    {
        minInterval = 0.9f;
        maxInterval = 1.3f;
    }
    else if (m_survivalTime < 60.0f)
    {
        minInterval = 0.75f;
        maxInterval = 1.1f;
    }
    else
    {
        minInterval = 0.65f;
        maxInterval = 0.95f;
    }

    std::uniform_real_distribution<float> randomInterval
    {
        minInterval, maxInterval
    };

    m_spawnInterval = randomInterval(randomEngine);

}

std::unique_ptr<BowlingBall> SpawnManager::CreateBall(float survivalTime, const TextureManager& textureManager)
{
    int type{};

    // 30초 이후부터 커브 공 등장
    if (30.0f <= survivalTime)
    {
        std::uniform_int_distribution<int> randomType{ 0, 1 };

        type = randomType(randomEngine);
    }

    std::unique_ptr<BowlingBall> ball{};

    switch (type)
    {
    case 0:
        ball = std::make_unique<StraightBall>();

        ball->SetTextures(
            textureManager.Get(TextureType::StraightBallRoll),
            textureManager.Get(TextureType::StraightBallDestroy)
        );
        break;

    case 1:
        ball = std::make_unique<CurveBall>();

        ball->SetTextures(
            textureManager.Get(TextureType::CurveBallRoll),
            textureManager.Get(TextureType::CurveBallDestroy)
        );
        break;
    }

    return ball;
}

bool SpawnManager::CanSpawnItem() const
{
    return m_itemSpawnInterval <= m_itemSpawnTimer;
}

std::unique_ptr<Item> SpawnManager::CreateItem()
{
    std::unique_ptr<Item> item = std::make_unique<Item>();

    std::uniform_int_distribution<int> randomType{ 0, 2 };

    switch (randomType(randomEngine))
    {
    case 0:
        item->SetType(ItemType::Speed);
        break;

    case 1:
        item->SetType(ItemType::Invincible);
        break;

    case 2:
        item->SetType(ItemType::Gun);
        break;
    }

    return item;
}

void SpawnManager::ResetItemSpawnTimer()
{
    m_itemSpawnTimer = 0.0f;
}
