#include "GamePCH.h"
#include "SortingPlayer.h"
#include "SortingScene.h"

SortingPlayer::SortingPlayer(BaseScene* pScene, Mesh* pMesh, Material* pMaterial, vec3 position, int playerNum, PlayerController* pController) :
	Player(pScene, pMesh, pMaterial, position, playerNum, pController)
{
	m_Rotation = vec3(25);

	CreatePhysicsBody(true);
	m_pPhysicsBody->CreateBox(1, false);

}

SortingPlayer::~SortingPlayer()
{

}

void SortingPlayer::Update(float delta)
{
	Player::Update(delta);
}
