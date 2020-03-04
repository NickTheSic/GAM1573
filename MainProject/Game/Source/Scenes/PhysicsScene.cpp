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

    SceneGLFlags = 0;

	ActiveCamera = new Camera(this, vec3(0, 0, -10), 50, 1, 0.1f, 800.f);

	m_pPlayerController = new PlayerController();

    m_pPhysicsWorld = new fw::PhysicsWorld2D(pResourceManager->GetShader("DebugDraw"), pGame->GetFramework());

	//Bacakground Objects first
	Mesh* groundMesh = pResourceManager->GetMesh("GroundBox");
	Ground = AddGameObject(new GameObject(this, "Ground", vec3(0, -4, 0.1),vec3(0, -0, 0), vec3(1,1,1), groundMesh, pResourceManager->GetMaterial("Ground")));
	Ground->CreatePhysicsBody(false);
	Ground->MakePhysicsBox(vec2(5, 1));

	GameObject* player = AddGameObject(new Player(this, pResourceManager->GetMesh("Box"), pResourceManager->GetMaterial("Megaman"), vec3(0, 0, 0), 0, m_pPlayerController));
	player->CreatePhysicsBody(true);
	player->MakePhysicsBox(vec2(1, 1));
    m_pPlayer = dynamic_cast<Player*>(player);

    GameObject* joint = AddGameObject(new GameObject(this, "Joint", vec3(0, 0, 0.1), vec3(0, -0, 0), vec3(1, 1, 1), groundMesh, pResourceManager->GetMaterial("Ground")));
    joint->CreatePhysicsBody(true);
    joint->MakePhysicsBox(vec2(3, 2));

    m_pPhysicsWorld->CreateRevoluteJoint(Ground->GetPhysicsBody(), joint->GetPhysicsBody(), vec3(0,3,0));

    BaseScene::Init(pGame, pResourceManager, isActive);
}

void PhysicsScene::Update(float delta)
{
    BaseScene::Update(delta);

    if (m_pPlayer != nullptr)
    {
        m_pPlayer->GetMatrix()->CreateTranslation(m_pPlayer->GetPosition());
    }

    //TODO: Change this later
    m_pPlayerController->SetOldFlags();


    ImGui::Begin("Box2D Debug Draw");

    if (ImGui::Button("Debug Active"))
    {
        fw::PhysicsWorld2D* pWorld = dynamic_cast<fw::PhysicsWorld2D*>(m_pPhysicsWorld);
        if (pWorld)
        {
            pWorld->SetDoesDebug(true);
        }
    }
    if (ImGui::Button("Debug Deactivate"))
    {
        fw::PhysicsWorld2D* pWorld = dynamic_cast<fw::PhysicsWorld2D*>(m_pPhysicsWorld);
        if (pWorld)
        {
            pWorld->SetDoesDebug(false);
        }
    }

    ImGui::End();
}

void PhysicsScene::ActivateScene()
{
	BaseScene::ActivateScene();
}

void PhysicsScene::OnEvent(fw::Event* pEvent)
{
    BaseScene::OnEvent(pEvent);
	m_pPlayerController->OnEvent(pEvent);
}
