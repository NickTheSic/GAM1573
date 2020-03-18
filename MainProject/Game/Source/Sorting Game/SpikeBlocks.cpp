#include "GamePCH.h"
#include "SpikeBlocks.h"

SpikeBlocks::SpikeBlocks(BaseScene* pScene, std::string name, vec3 pos, vec3 rot, vec3 scale, Mesh* pMesh, Material* pMaterial)
	: GameObject(pScene, name, pos, rot, scale, pMesh, pMaterial)
{
	CreatePhysicsBody(false);
	m_pPhysicsBody->CreateBox(scale, true);
}

SpikeBlocks::~SpikeBlocks()
{
}

void SpikeBlocks::OnHitFunction(GameObject* objA, GameObject* objB)
{
	if (this == dynamic_cast<SpikeBlocks*>(objA))
	{
		objB->Reset();
	}
	else if (this == dynamic_cast<SpikeBlocks*>(objB))
	{
		objA->Reset();
	}
}
