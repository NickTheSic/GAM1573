#pragma once
#include "../Scenes/BaseScene.h"
#include "Base/ObjectPool.h"

class SensorBlock;
class fw::SoundObject;
class PlayerController;
class Player;

class SortingScene :
	public BaseScene
{
public:
	SortingScene();
	~SortingScene();

	void OnEvent(fw::Event* pEvent);

	void Init(Game* game, ResourceManager* pResourceManager, bool active = true) override;
	void Update(float delta) override;
	void Reset() override;

	void ShootBall();

	void IncreaseScore() { CurrentScore++; };
	void DecreaseScore() { CurrentScore--; };

	void IncreaseDeathCount() { DeadBalls++; };

protected:

	PlayerController* m_pController;

    fw::SoundObject* m_SFX;

	Player* m_pPlayer = nullptr;
	
	Material* mats[3];

	void CreateBoarders();

	//std::vector<std::future<void>> m_Futures;

	void PopulateFallingPool();
	GameObjectPool m_FallingObjects;
	//ObjectPool<SortingObject*> m_FallingObjects;

	void CreateMainSensorBlocks();
	SensorBlock* m_SensorBlocks[3] = {}; //3 Colour of blocks, so 3 blocks

	int CurrentScore = 0;
	int DeadBalls = 0;
};

