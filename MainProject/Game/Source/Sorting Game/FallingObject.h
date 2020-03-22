#pragma once
#include "../GameObjects/GameObject.h"

class FallingObject :
	public GameObject
{
public:
	//this, "AFallingObject", vec3(2.f - i % 5, 20.f, 0), 0, FALLING_SPHERE_RADIUS,
	//	m_pGame->GetResourceManager()->GetMesh("Data/3D/sphere.obj"
	FallingObject(BaseScene* pScene, std::string name, vec3 pos, vec3 rot, vec3 scale, 
		Mesh* pMesh, Material* pMaterial, 
		float radius, unsigned char category)
		: GameObject (pScene, name, pos, rot, scale, pMesh, pMaterial)
	{
		CreatePhysicsBody(true);
		GetPhysicsBody()->CreateCircle(radius, false);
		GetPhysicsBody()->SetCollisionFilter(0xffff, category);
	}
	~FallingObject()
	{

	}
};

