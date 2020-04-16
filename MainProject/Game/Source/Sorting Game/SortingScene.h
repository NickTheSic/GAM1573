#pragma once
#include "../Scenes/BaseScene.h"
#include "Base/ObjectPool.h"

#include <memory>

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
	void Draw() override;
	void Reset() override;

	void ShootBall();

	void IncreaseScore() { CurrentScore++; };
	void DecreaseScore() { CurrentScore--; };

	void IncreaseDeathCount() { DeadBalls++; };

protected:
	GameObject* m_HUDBallsRemainingReference;

	std::unique_ptr<Light> HUDLight;
	std::vector<Light*> m_HUDLights;

	PlayerController* m_pController;

	const static int SOUNDS = 3; //Had to make it static
    fw::SoundObject* m_SFX[SortingScene::SOUNDS];

	Player* m_pPlayer = nullptr;
	
	Material* mats[3];

	void CreateBoarders();

	void PopulateFallingPool();
	GameObjectPool m_FallingObjects;

	void CreateMainSensorBlocks();
	SensorBlock* m_SensorBlocks[3] = {}; //3 Colour of blocks, so 3 blocks

	int CurrentScore = 0;
	int DeadBalls = 0;
};

