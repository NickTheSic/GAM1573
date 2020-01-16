#include "GamePCH.h"
#include "PhysicsScene.h"
#include "Base/ResourceManager.h"
#include "GameObjects/Player.h"

void PhysicsScene::Init(Game* pGame, ResourceManager* pResourceManager, bool isActive)
{
	m_pGame = pGame;

    //m_pPlayer = AddGameObject(new Player(pGame, ))

    BaseScene::Init(pGame, pResourceManager, isActive);
}
