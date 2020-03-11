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

protected:

	void PopulateFallingPool();
	GameObjectPool m_FallingObjects;
	//ObjectPool<SortingObject*> m_FallingObjects;

	SensorBlock* Blocks[3]; //3 Colour of blocks, so 3 blocks

};

