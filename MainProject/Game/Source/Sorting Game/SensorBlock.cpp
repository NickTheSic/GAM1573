#include "GamePCH.h"
#include "Scenes/BaseScene.h"
#include "SensorBlock.h"

SensorBlock::SensorBlock(BaseScene* pScene, std::string name, vec3 pos, vec3 rot, vec3 scale, Mesh* pMesh, Material* pMaterial, SortColour col)
	: GameObject(pScene, name, pos, rot,scale, pMesh, pMaterial)
{

	//Setup Physics Body
	m_pPhysicsBody = pScene->GetPhysicsWorld()->CreateBody(pos, 0, false, this);
	m_pPhysicsBody->CreateBox(SENSOR_SIZE, true);

	Colour = col;

}

SensorBlock::~SensorBlock()
{

}
