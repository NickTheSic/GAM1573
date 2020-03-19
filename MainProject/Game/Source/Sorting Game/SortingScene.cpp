#include "GamePCH.h"
#include "Base/ResourceManager.h"
#include "GameObjects/Camera.h"
#include "Game.h"
#include "SensorBlock.h"
#include "SortingConstants.h"
#include "SortingScene.h"
#include "SortingPlayer.h"
#include "SpikeBlocks.h"
#include "GameObjects/PlayerController.h"

SortingScene::SortingScene()
{
	bIsActive = false;
	m_pGame = nullptr;
	ActiveCamera = nullptr;
	SceneGLFlags = 0;

}

SortingScene::~SortingScene()
{
	m_FallingObjects.ClearPool();
	delete m_pController;
}

void SortingScene::OnEvent(fw::Event* pEvent)
{
	BaseScene::OnEvent(pEvent);

	m_pController->OnEvent(pEvent);

	if (fw::InputEvent* pIE = dynamic_cast<fw::InputEvent*>(pEvent))
	{
		if (pIE->GetKeyCode() == ' ')
			ShootBall();

        if (pIE->GetKeyCode() == 'R')
        {
            for (auto g : m_pGameObjects)
            {
                g->Reset();
            }
        }
	}
}

void SortingScene::Init(Game* game, ResourceManager* pResourceManager, bool active)
{
	m_pGame = game;

	ActiveCamera = new Camera(this, vec3(0, 10, -10), 100, 1.0);
	ActiveCamera->SetLookAtView(vec3(0, 10, 0));

	m_pPhysicsWorld = new fw::PhysicsWorld2D(pResourceManager->GetShader("DebugDraw"), game->GetFramework());

    m_SFX = m_pGame->GetResourceManager()->GetSound("SFX1");

	mats[0] = pResourceManager->GetMaterial("RedMat");
	mats[1] = pResourceManager->GetMaterial("BlueMat");
	mats[2] = pResourceManager->GetMaterial("GreenMat");

	m_pGame->CreateNewBoxMesh("SensorBox", SENSOR_SIZE);

	SpikeBlocks* SpikeLeft = new SpikeBlocks(this, "Spike Left", vec2(-5.5, 0.8), 0, vec2(6,2),
		pResourceManager->GetMesh("Box"), pResourceManager->GetMaterial("Spikes"));

	m_pGameObjects.push_back(SpikeLeft);

	SpikeBlocks* SpikeRight = new SpikeBlocks(this, "Spike Right", vec2(5.5, 0.8), 0, vec2(6, 2),
		pResourceManager->GetMesh("Box"), pResourceManager->GetMaterial("Spikes"));

	m_pGameObjects.push_back(SpikeRight);

	CreateBoarders();

	//Load Async Populate Pool?
	//m_Futures.push_back(std::async(std::launch::async, &SortingScene::PopulateFallingPool, this));
	PopulateFallingPool();

	m_pController = new PlayerController();
	SortingPlayer* sPlayer = new SortingPlayer(this, m_pGame->GetResourceManager()->GetMesh("Data/3D/cube.obj"),
		mats[1], vec3(0, 15), 0, m_pController);
	m_pPlayer = sPlayer;
	m_pGameObjects.push_back(sPlayer);

	GameObject* playerBarrier = new GameObject(this, "Player Barrier", vec2(-9.5, 13), vec3(0), 1,
		m_pGame->GetResourceManager()->GetMesh("Box"), mats[0]);
	playerBarrier->CreatePhysicsBody(false);

	m_pPhysicsWorld->CreatePrismaticJoint(sPlayer->GetPhysicsBody(), playerBarrier->GetPhysicsBody(), vec2(-9.5, 13), vec2(1, 0));

	m_pGameObjects.push_back(playerBarrier);
	//Load Async?
	//m_Futures.push_back(std::async(std::launch::async, &SortingScene::CreateMainSensorBlocks, this));
	CreateMainSensorBlocks();
	SetSceneGLFlags(2);
	BaseScene::Init(game, pResourceManager, active);
}

void SortingScene::Update(float delta)
{
	BaseScene::Update(delta);

	ImGui::Begin("ShootBall");
	if (ImGui::Button("Shoot"))
		ShootBall();
	ImGui::End();

}

void SortingScene::ShootBall()
{
	if (m_FallingObjects.PoolSize() > 0)
	{
		GameObject* nFO = m_FallingObjects.GetObjectFromPool();

		vec3 pos = m_pPlayer->GetPosition();
		pos.y -= 1;
		nFO->GetPhysicsBody()->SetPosition(pos);
		nFO->SetPosition(pos);
        
		m_pGameObjects.push_back(nFO);

        //m_pGame->GetSoundPlayer()->PlaySound(m_SFX);
	}
}

void SortingScene::CreateBoarders()
{
	Material* BorderMat = m_pGame->GetResourceManager()->GetMaterial("Concrete");
	Mesh* box = m_pGame->GetResourceManager()->GetMesh("Box");
	//Full boundaries
	float BoxHeight = 11;
	vec2 HeigtBox(1, BoxHeight);
	GameObject* left =  new GameObject(this, "Left Wall", vec3(-9.5, 5), vec3(0), HeigtBox,
		box, BorderMat);

	left->CreatePhysicsBody(false);
	left->GetPhysicsBody()->CreateBox(HeigtBox, false);

	GameObject* right = new GameObject(this, "Right Wall", vec3(9.5, 5), vec3(0), HeigtBox,
		box,
		BorderMat);

	right->CreatePhysicsBody(false);
	right->GetPhysicsBody()->CreateBox(HeigtBox, false);

	GameObject* bottom = new GameObject(this, "Bottom Wall", vec3(0, -1), vec3(0), vec3(20, 1),
		box,
		BorderMat);

	bottom->CreatePhysicsBody(false);
	bottom->GetPhysicsBody()->CreateBox(vec2(20,1), false);

	m_pGameObjects.push_back(left);
	m_pGameObjects.push_back(right);
	m_pGameObjects.push_back(bottom);


	//TO keep things stacked
	GameObject* lBorder = new GameObject(this, "Bottom Wall", vec3(-1.75, 2.5), vec3(0), vec3(1, 5),
		box,
		BorderMat);

	GameObject* rBorder = new GameObject(this, "Bottom Wall", vec3(1.75, 2.5), vec3(0), vec3(1, 5),
		box,
		BorderMat);

	lBorder->CreatePhysicsBody(false);
	lBorder->GetPhysicsBody()->CreateBox(vec2(1,5), false);
	rBorder->CreatePhysicsBody(false);
	rBorder->GetPhysicsBody()->CreateBox(vec2(1, 5), false);

	GameObject* LRotator = new GameObject(this, "Left Rotator", vec3(1.75f, 5), vec3(0), vec3(3.5f, 0.6f),
		box, BorderMat);

	//LRotator->CreateKinematicPhysicsBody(); 
	LRotator->CreatePhysicsBody(true);
	LRotator->GetPhysicsBody()->CreateBox(vec2(3.5f, 0.6f), false);

	m_pPhysicsWorld->CreateRevoluteMotorJoint(LRotator->GetPhysicsBody(), rBorder->GetPhysicsBody(), vec3(1.75f, 5), 4);

	m_pGameObjects.push_back(lBorder);
	m_pGameObjects.push_back(rBorder);
	m_pGameObjects.push_back(LRotator);

}

void SortingScene::PopulateFallingPool()
{
	for (int i = 0; i < NUM_FALL_OBJECTS; i++)
	{
		GameObject* nGO = new GameObject(this, "AFallingObject", vec3(2.f-i%5, 20.f, 0), 0, FALLING_SPHERE_RADIUS,
			m_pGame->GetResourceManager()->GetMesh("Data/3D/sphere.obj")
            /*m_pGame->GetResourceManager()->GetMesh("Data/3D/Stat.obj")*/,
			mats[i%3]);

		nGO->CreatePhysicsBody(true);
		nGO->GetPhysicsBody()->CreateCircle(FALLING_SPHERE_RADIUS, false);

		m_FallingObjects.ReturnObjectToPool(nGO);
	}
}

void SortingScene::CreateMainSensorBlocks()
{
	vec2 pos;
	pos.x = 0;
	for (char s = 0; s < 3; s++)
	{

		pos.y = 0.5f + SENSOR_SIZE * s;
		m_SensorBlocks[s] = new SensorBlock(this, "SensorBlock", pos, 0, 1, 
			m_pGame->GetResourceManager()->GetMesh("SensorBox"), 
			mats[s], s);

		m_pGameObjects.push_back(m_SensorBlocks[s]);

	}
}
