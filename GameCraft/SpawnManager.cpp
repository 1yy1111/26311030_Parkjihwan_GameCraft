#include "SpawnManager.h"
#include "BowlingBall.h"
#include "StraightBall.h"
#include "CurveBall.h"
#include "ZigzagBall.h"
#include "BounceBall.h"
#include "Item.h"
#include "TextureManager.h"
#include <random>
#include <cmath>

namespace
{
    std::mt19937 randomEngine{ std::random_device{}() };

    // 아이템 생성 설정
    constexpr float ITEM_SPAWN_CHANCE{ 0.2f };
    constexpr float ITEM_PITY_TIME{ 10.0f };

    // 아이템 등장 가중치
    constexpr int SPEED_ITEM_WEIGHT{ 40 };
    constexpr int INVINCIBLE_ITEM_WEIGHT{ 30 };
    constexpr int GUN_ITEM_WEIGHT{ 30 };
}

void SpawnManager::Init()
{
    m_spawnTimer = 0.0f;
    m_survivalTime = 0.0f;

    m_itemSpawnTimer = 0.0f;
    m_canSpawnItem = false;

    UpdateSpawnInterval();
}

void SpawnManager::Update(float deltaTime, float survivalTime)
{
    m_spawnTimer += deltaTime;
    m_survivalTime = survivalTime;

    UpdateItemSpawn(deltaTime);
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

    std::uniform_real_distribution<float> randomInterval{ minInterval, maxInterval };

    m_spawnInterval = randomInterval(randomEngine);
}

std::unique_ptr<BowlingBall> SpawnManager::CreateBall(float survivalTime, const TextureManager& textureManager)
{
    int type{3};

    if (60.0f <= survivalTime)
    {
        std::discrete_distribution<int> randomType{ 10, 8, 6, 20 };

        type = randomType(randomEngine);
    }
    else if (45.0f <= survivalTime)
    {
        std::discrete_distribution<int> randomType{ 10, 8, 6 };

        type = randomType(randomEngine);
    }
    else if (30.0f <= survivalTime)
    {
        std::discrete_distribution<int> randomType{ 10, 8 };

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

    case 2:
        ball = std::make_unique<ZigzagBall>();

        ball->SetTextures(
            textureManager.Get(TextureType::ZigzagBallRoll),
            textureManager.Get(TextureType::ZigzagBallDestroy)
        );
        break;

    case 3:
        ball = std::make_unique<BounceBall>();

        ball->SetTextures(
            textureManager.Get(TextureType::BounceBallRoll),
            textureManager.Get(TextureType::BounceBallDestroy)
        );
        break;
    }

    return ball;
}

void SpawnManager::UpdateItemSpawn(float deltaTime)
{
    if (m_canSpawnItem || 0.0f >= deltaTime)
    {
        return;
    }

    m_itemSpawnTimer += deltaTime;

    // 천장 도달 시 확정 생성
    if (ITEM_PITY_TIME <= m_itemSpawnTimer)
    {
        m_canSpawnItem = true;
        return;
    }

    // 프레임 시간에 따른 생성 확률
    float spawnChance = 1.0f - std::pow(1.0f - ITEM_SPAWN_CHANCE, deltaTime);

    std::bernoulli_distribution randomSpawn{ spawnChance };

    m_canSpawnItem = randomSpawn(randomEngine);
}

bool SpawnManager::CanSpawnItem() const
{
    return m_canSpawnItem;
}

void SpawnManager::ResetItemSpawnTimer()
{
    m_itemSpawnTimer = 0.0f;
    m_canSpawnItem = false;
}

std::unique_ptr<Item> SpawnManager::CreateItem()
{
    std::unique_ptr<Item> item = std::make_unique<Item>();

    std::discrete_distribution<int> randomType
    {
        SPEED_ITEM_WEIGHT,
        INVINCIBLE_ITEM_WEIGHT,
        GUN_ITEM_WEIGHT
    };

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