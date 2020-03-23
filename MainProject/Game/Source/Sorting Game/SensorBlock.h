#pragma once
#include "../GameObjects/GameObject.h"
#include "SortingConstants.h"

class SensorBlock :
	public GameObject
{
public:
	SensorBlock(BaseScene* pScene, std::string name, vec3 pos, vec3 rot, vec3 scale, Mesh* pMesh, Material* pMaterial, char col);
	~SensorBlock();

	void OnHitFunction(GameObject* objA, GameObject* objB) override;
	void OnCollisionEnd(GameObject* objA, GameObject* objB) override;

	void Reset() override;

	int GetContainingBalls() { return m_ContainingBalls; };

protected:
	char Colour;

	int m_ContainingBalls = 0;
};

