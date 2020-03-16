#pragma once
#include "../GameObjects/GameObject.h"
#include "SortingConstants.h"

class SensorBlock :
	public GameObject
{
public:
	SensorBlock(BaseScene* pScene, std::string name, vec3 pos, vec3 rot, vec3 scale, Mesh* pMesh, Material* pMaterial, char col);
	~SensorBlock();

protected:
	char Colour;
};

