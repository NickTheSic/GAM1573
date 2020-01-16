#pragma once
#include "BaseScene.h"

class Player;
class Camera;
class GameObject;

class PhysicsScene :
    public BaseScene
{
public:
    void Init(Game* pGame, ResourceManager* pResourceManager, bool isActive = true) override;

protected:
	Game* m_pGame;

    Player* m_pPlayer;
    Camera* m_pCamera;

    GameObject* Ground;

};

