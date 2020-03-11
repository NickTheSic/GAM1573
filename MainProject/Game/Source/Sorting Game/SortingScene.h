#pragma once
#include "../Scenes/BaseScene.h"
#include "Base/ObjectPool.h"

class SensorBlock;

class SortingScene :
	public BaseScene
{
public:
	SortingScene();
	~SortingScene();

	void Init(Game* game, ResourceManager* pResourceManager, bool active = true) override;
	void Update(float delta) override;

protected:

	std::vector<std::future<void>> m_Futures;

	void PopulateFallingPool();
	GameObjectPool m_FallingObjects;
	//ObjectPool<SortingObject*> m_FallingObjects;

	void CreateMainSensorBlocks();
	SensorBlock* m_SensorBlocks[3]; //3 Colour of blocks, so 3 blocks

};

