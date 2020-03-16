#include "GamePCH.h"
#include "SortingPlayer.h"
#include "SortingScene.h"

SortingPlayer::SortingPlayer(BaseScene* pScene, Mesh* pMesh, Material* pMaterial, vec3 position, int playerNum, PlayerController* pController) :
	Player(pScene, pMesh, pMaterial, position, playerNum, pController)
{
	m_Rotation = vec3(25);

	CreatePhysicsBody(true);
	m_pPhysicsBody->CreateBox(1, false);

	//WeldedObject = new GameObject(pScene, "WeldedOBJ", vec2(m_Position.x, m_Position.y + 2.0f), vec3(25), 0.4, pMesh, pMaterial);
	//WeldedObject->CreatePhysicsBody(false);
	//WeldedObject->GetPhysicsBody()->CreateCircle(1, false);
	//
	//pScene->GetPhysicsWorld()->CreateWeldJoint(this->GetPhysicsBody(), WeldedObject->GetPhysicsBody(), WeldedObject->GetPosition() - m_Position);
}

SortingPlayer::~SortingPlayer()
{
	//delete WeldedObject;
}

void SortingPlayer::Update(float delta)
{
	Player::Update(delta);
}
