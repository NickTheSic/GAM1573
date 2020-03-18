#pragma once
#include "../GameObjects/GameObject.h"

class SpikeBlocks :
	public GameObject
{
public:
	SpikeBlocks(BaseScene* pScene, std::string name, vec3 pos, vec3 rot, vec3 scale, Mesh* pMesh, Material* pMaterial);
	~SpikeBlocks();

	void OnHitFunction(GameObject* objA, GameObject* objB) override;
};

