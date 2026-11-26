#pragma once
#include "Character.h"
#include "BuffManager.h"

class Player : public Character
{
public:
    int Init() override;
    void Destroy() override;
    int Update() override;
    int Render() override;

    BuffManager& GetBuffManager();
    const BuffManager& GetBuffManager() const;

private:
    int m_txPlayer{ -1 };

    BuffManager m_buffManager;
};