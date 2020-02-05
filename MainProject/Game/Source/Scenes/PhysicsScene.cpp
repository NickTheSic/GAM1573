#include "GamePCH.h"
#include "PhysicsScene.h"
#include "Game.h"
#include "Base/ResourceManager.h"
#include "GameObjects/PlayerController.h"
#include "GameObjects/Camera.h"
#include "GameObjects/Player.h"
#include "Base/Mesh.h"


PhysicsScene::~PhysicsScene()
{
	delete m_pPlayerController;
}

void PhysicsScene::Init(Game* pGame, ResourceManager* pResourceManager, bool isActive)
{
	m_pGame = pGame;

	ActiveCamera = new Camera(this, vec3(0, 0, -10), 50, 1);

	m_pPlayerController = new PlayerController();

    m_pPhysicsWorld = new fw::PhysicsWorld2D(pResourceManager->GetShader("DebugDraw"));

	//Bacakground Objects first
	Mesh* groundMesh = pResourceManager->GetMesh("GroundBox");
	//Mesh* groundMesh = m_pGame->CreateNewCubeMesh("GroundBox", vec3(5, 2, -1));
	Ground = AddGameObject(new GameObject(this, "Ground", vec3(0, -4, 0),vec3(0, -4, 0), vec3(0, -4, 0), groundMesh, pResourceManager->GetMaterial("Ground")));
	//Ground = AddGameObject(new GameObject(this, groundMesh, pResourceManager->GetMaterial("CubeMaterial"), vec3(0, -4, 0)));
	Ground->CreatePhysicsBody(false);
	Ground->MakeBox(vec2(5, 1));

	GameObject* player = AddGameObject(new Player(this, pResourceManager->GetMesh("Box"), pResourceManager->GetMaterial("MegaMan"), vec3(0, 0, 0), 0, m_pPlayerController));
	m_pPlayer = (Player*)player;
	m_pPlayer->CreatePhysicsBody(true);
	m_pPlayer->MakeBox(vec2(1, 1));

    BaseScene::Init(pGame, pResourceManager, isActive);

	ActivateScene();
}

void PhysicsScene::Update(float delta)
{
    BaseScene::Update(delta);

    if (m_pPlayer != nullptr)
    {
        m_pPlayer->GetMesh()->m_EditableWorldMat.CreateTranslation(m_pPlayer->GetPosition());
    }
}

void PhysicsScene::ActivateScene()
{
	BaseScene::ActivateScene();
	//glDisable(GL_DEPTH_TEST);
	//glEnable(GL_CULL_FACE);

	//SceneGLFlags = 0;
	//m_pGame->SetGLFlags(SceneGLFlags);
	//glCullFace(GL_BACK);
}

void PhysicsScene::OnEvent(fw::Event* pEvent)
{
	m_pPlayerController->OnEvent(pEvent);
}
