#include "GamePCH.h"
#include "PhysicsScene.h"
#include "Base/ResourceManager.h"
#include "GameObjects/PlayerController.h"
#include "GameObjects/Camera.h"
#include "GameObjects/Player.h"


PhysicsScene::~PhysicsScene()
{
	delete m_pPlayerController;
}

void PhysicsScene::Init(Game* pGame, ResourceManager* pResourceManager, bool isActive)
{
	m_pGame = pGame;

	ActiveCamera = new Camera(this, vec2(0, 0), vec2(1 / 5.0f, 1 / 5.0f));

	m_pPlayerController = new PlayerController();

	GameObject* player = AddGameObject(new Player(this, pResourceManager->GetMesh("Box"), pResourceManager->GetMaterial("MegaMan"), vec2(0, 0), 0, m_pPlayerController));
	m_pPlayer = (Player*)player;

    BaseScene::Init(pGame, pResourceManager, isActive);

	ActivateScene();
}

void PhysicsScene::OnEvent(fw::Event* pEvent)
{
	m_pPlayerController->OnEvent(pEvent);
}
