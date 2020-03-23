#include "GamePCH.h"
#include "Scenes/BaseScene.h"
#include "SensorBlock.h"
#include "FallingObject.h"
#include "SortingScene.h"

SensorBlock::SensorBlock(BaseScene* pScene, std::string name, vec3 pos, vec3 rot, vec3 scale, Mesh* pMesh, Material* pMaterial, char col)
	: GameObject(pScene, name, pos, rot,scale, pMesh, pMaterial)
{

	//Setup Physics Body
	m_pPhysicsBody = pScene->GetPhysicsWorld()->CreateBody(pos, 0, false, this);
	m_pPhysicsBody->CreateBox(SENSOR_SIZE, true);
	unsigned char color[3] = { 1,2,4 };
	m_pPhysicsBody->SetCollisionFilter(color[col], color[col]);
	Colour = col;
	m_ContainingBalls = 0;
}

SensorBlock::~SensorBlock()
{

}

void SensorBlock::OnHitFunction(GameObject* objA, GameObject* objB)
{
	if (this == objA)
	{
		if (FallingObject* fo = dynamic_cast<FallingObject*>(objB))
		{
			SortingScene* psScene = dynamic_cast<SortingScene*>(m_pScene);
			m_ContainingBalls++;
			psScene->IncreaseScore();
		}
	}

	if (this == objB)
	{
		if (FallingObject* fo = dynamic_cast<FallingObject*>(objA))
		{
			SortingScene* psScene = dynamic_cast<SortingScene*>(m_pScene);
			psScene->IncreaseScore();
			m_ContainingBalls++;
		}
	}
}

void SensorBlock::OnCollisionEnd(GameObject* objA, GameObject* objB)
{
	if (this == objA)
	{
		if (FallingObject* fo = dynamic_cast<FallingObject*>(objB))
		{
			SortingScene* psScene = dynamic_cast<SortingScene*>(m_pScene);
			psScene->DecreaseScore();
		}
	}

	if (this == objB)
	{
		if (FallingObject* fo = dynamic_cast<FallingObject*>(objA))
		{
			SortingScene* psScene = dynamic_cast<SortingScene*>(m_pScene);
			psScene->DecreaseScore();
		}
	}
}

void SensorBlock::Reset()
{
	GameObject::Reset();

	m_ContainingBalls = 0;
}
