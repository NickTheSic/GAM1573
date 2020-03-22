#include "GamePCH.h"
#include "SpikeBlocks.h"
#include "FallingObject.h"
#include "SortingScene.h"

SpikeBlocks::SpikeBlocks(BaseScene* pScene, std::string name, vec3 pos, vec3 rot, vec3 scale, Mesh* pMesh, Material* pMaterial)
	: GameObject(pScene, name, pos, rot, scale, pMesh, pMaterial)
{
	CreatePhysicsBody(false);
	//CreateKinematicPhysicsBody();
	m_pPhysicsBody->CreateBox(scale, true);
}

SpikeBlocks::~SpikeBlocks()
{
}

void SpikeBlocks::OnHitFunction(GameObject* objA, GameObject* objB)
{
	SpikeBlocks* thisOBJ = this;
	SpikeBlocks* sA = dynamic_cast<SpikeBlocks*>(objA);
	SpikeBlocks* sB = dynamic_cast<SpikeBlocks*>(objB);

	if (thisOBJ == sA)
	{
		FallingObject* fo = dynamic_cast<FallingObject*>(objB);
		
		if (fo) fo->Reset();

		if (SortingScene* sScen = dynamic_cast<SortingScene*>(m_pScene))
			sScen->IncreaseDeathCount();
	}
	else if (thisOBJ == sB)
	{
		FallingObject* fo = dynamic_cast<FallingObject*>(objA);

		if (fo) fo->Reset();

		if(SortingScene* sScen = dynamic_cast<SortingScene*>(m_pScene))
			sScen->IncreaseDeathCount();
	}
}
