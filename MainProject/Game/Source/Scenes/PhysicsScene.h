#pragma once
#include "BaseScene.h"

class Player;
class Camera;
class GameObject;

class PhysicsScene :
    public BaseScene
{
public:
	~PhysicsScene();

    void Init(Game* pGame, ResourceManager* pResourceManager, bool isActive = true) override;

    void Update(float delta) override;

	void ActivateScene() override;

	void OnEvent(fw::Event* pEvent);

protected:

    Player* m_pPlayer = nullptr;
	class PlayerController* m_pPlayerController = nullptr;

    GameObject* Ground = nullptr;

};

