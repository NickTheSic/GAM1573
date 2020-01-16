#pragma once
#include "BaseScene.h"

class Player;

class PhysicsScene :
    public BaseScene
{
public:
    void Init(Game* pGame, bool isActive = true) override;

protected:
    //Player* m_pPlayer;
};

