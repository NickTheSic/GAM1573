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
#include "FallingObject.h"
#include "DemoScenes/TweenObject.h"
#include "Animation/TweenFuncs.h"
#include "Base/Light.h"

SortingScene::SortingScene()
{
	bIsActive = false;
	m_pGame = nullptr;
	ActiveCamera = nullptr;
	SceneGLFlags = 0;
	//m_SFX { };// = nullptr;
	m_pController = nullptr;
	mats[0] = mats[1] = mats[2] = nullptr;

	HUDLight = ( std::make_unique<Light>() );
	HUDLight->Color = vec3(2);
	HUDLight->LightPosition = vec3(0);
	HUDLight->Radius = INT_MAX;
	m_HUDLights.push_back(HUDLight.get());
}

SortingScene::~SortingScene()
{
	m_FallingObjects.ClearPool();
	delete m_pController;
	delete m_HUDBallsRemainingReference;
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
			Reset();
        }
	}
}

void SortingScene::Init(Game* game, ResourceManager* pResourceManager, bool active)
{
	m_pGame = game;

	ActiveCamera = new Camera(this, vec3(0, 10, -10), 100, 1.0);
	ActiveCamera->SetLookAtView(vec3(0, 10, 0));

	m_HUDCamera = new Camera(this, vec3(0, 0, -10));
	m_HUDCamera->SetOrthographicProjection(-50,50,-50,50);

	m_FBO = new fw::FBODefinition(600, 600, 1, 100, true);

	m_pPhysicsWorld = new fw::PhysicsWorld2D(pResourceManager->GetShader("DebugDraw"), game->GetFramework());

    m_SFX[0] = m_pGame->GetResourceManager()->GetSound("SFX1");
	m_SFX[1] = m_pGame->GetResourceManager()->GetSound("SFX2");
	m_SFX[2] = m_pGame->GetResourceManager()->GetSound("SFX3");

	mats[0] = pResourceManager->GetMaterial("RedMat");
	mats[1] = pResourceManager->GetMaterial("BlueMat");
	mats[2] = pResourceManager->GetMaterial("GreenMat");

	GameObject* BGOBJECT = new GameObject(this, "BG OBJ", vec2(0, 5), 0, 25,
		pResourceManager->GetMesh("Data/3D/InverseSphere.obj"),
		pResourceManager->GetMaterial("Concrete"));

	m_pGameObjects.push_back(BGOBJECT);

	m_pGame->CreateNewBoxMesh("SensorBox", SENSOR_SIZE);

	SpikeBlocks* SpikeLeft = new SpikeBlocks(this, "Spike Left", vec2(-5.5, 0.8), 0, vec2(6,2),
		pResourceManager->GetMesh("Box"), pResourceManager->GetMaterial("Spikes"));

	m_pGameObjects.push_back(SpikeLeft);

	SpikeBlocks* SpikeRight = new SpikeBlocks(this, "Spike Right", vec2(5.5, 0.8), 0, vec2(6, 2),
		pResourceManager->GetMesh("Box"), pResourceManager->GetMaterial("Spikes"));

	m_pGameObjects.push_back(SpikeRight);

	CreateBoarders();

	PopulateFallingPool();

	m_pController = new PlayerController();
	SortingPlayer* sPlayer = new SortingPlayer(this, m_pGame->GetResourceManager()->GetMesh("Data/3D/cube.obj"),
		mats[1], vec3(0, 15), 0, m_pController);
	m_pPlayer = sPlayer;
	m_pGameObjects.push_back(sPlayer);

	GameObject* playerBarrier = new GameObject(this, "Player Barrier", vec2( 0, 13), vec3(0), 1,
		m_pGame->GetResourceManager()->GetMesh("Box"), mats[0]);
	playerBarrier->CreatePhysicsBody(false);

	m_pPlayer->m_TweenObj = new TweenObject(0.0f, 15.0f, 2.0f, &m_pPlayer->GetPositionPointer()->y);
	m_pPlayer->m_TweenObj->SetTweenFunction( TweenFunc_ElasticEaseOut );

	m_pPhysicsWorld->CreatePrismaticJoint(sPlayer->GetPhysicsBody(), 
		playerBarrier->GetPhysicsBody(), vec2(0, 13),vec2(1, 0));

	m_pGameObjects.push_back(playerBarrier);

	CreateMainSensorBlocks();
	SetSceneGLFlags(2);

	Light* light1 = new Light;
	light1->Color = vec3(1, 0, 0);
	light1->LightPosition = vec3(-2, 4, -2);

	Light* light2 = new Light;
	light2->Color = vec3(0, 1, 0);
	light2->LightPosition = vec3(8, -16, -5);


	Light* light3 = new Light;
	light3->Color = vec3(0.3, 0.0, 1);
	light3->LightPosition = vec3(-8, 16, 5);

	m_Light.push_back(light1);
	m_Light.push_back(light2);
	m_Light.push_back(light3);

	BaseScene::Init(game, pResourceManager, active);

	fw::PhysicsWorld2D* pWorld = static_cast<fw::PhysicsWorld2D*>(m_pPhysicsWorld);
	pWorld->SetDoesDebug(false);
}

void SortingScene::Update(float delta)
{
	BaseScene::Update(delta);

	m_Light[2]->LightPosition = m_pPlayer->GetPosition();

	int rayCheck = 0;
	for (char sb = 0; sb < 3; sb++)
	{
		rayCheck += m_SensorBlocks[sb]->GetContainingBalls() ;
	}

	if (rayCheck > 10)
	{
		m_pPhysicsWorld->RaycastLineAll(0, vec3(0, 10, 0));
		//This is when we cast a ray and return some of the balls to the pool
	}
	
	//ImGui::Begin("Rules");
	//ImGui::Text("The spikes kill");
	//ImGui::Text("Only the coloured balls\nin the right box\ncount towards score");
	//ImGui::Text("Prismatic and revolute joint\nSensors, Object pooling objects\nCollision Filtering");
	//ImGui::End();

}

void SortingScene::Draw()
{
	//m_FBO->Bind();
	BaseScene::Draw();
	//m_FBO->Unbind();


	//Display the balls remaining in a hud like camera
	for (int i = 0; i < m_FallingObjects.PoolSize(); i++)
	{
		m_HUDBallsRemainingReference->SetPosition(vec3((i * 2) - 20, 40 + (i % 2), 0));
		m_HUDBallsRemainingReference->Draw(m_HUDCamera, m_HUDLights);
	}

	//IDK hud stuff for displaying score I guess?
	for (int i = 0; i < CurrentScore; i++)
	{
		m_HUDBallsRemainingReference->SetPosition(vec3(12 + (i % 2), (i * 2) , 0));
		m_HUDBallsRemainingReference->Draw(m_HUDCamera, m_HUDLights);
	}
}

void SortingScene::Reset()
{
	BaseScene::Reset();

	DeadBalls = 0;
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

		static int previousNum = -1;

		int r = rand() % SOUNDS;
		if (r == previousNum)
			r = (1 + r) % SOUNDS;
		previousNum = r;
        m_pGame->GetSoundPlayer()->PlaySound(m_SFX[r]);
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

	LRotator->CreatePhysicsBody(true);
	LRotator->GetPhysicsBody()->CreateBox(vec2(3.5f, 0.6f), false);

	m_pPhysicsWorld->CreateRevoluteMotorJoint(LRotator->GetPhysicsBody(), rBorder->GetPhysicsBody(), vec3(1.75f, 5), 4);

	m_pGameObjects.push_back(lBorder);
	m_pGameObjects.push_back(rBorder);
	m_pGameObjects.push_back(LRotator);

}

void SortingScene::PopulateFallingPool()
{
	unsigned char cols[3] = { 1,2,4 };
	for (int i = 0; i < NUM_FALL_OBJECTS; i++)
	{
		FallingObject* nGO = new FallingObject(this, "AFallingObject", vec3(2.f-i%5, 20.f, 0), 0, FALLING_SPHERE_RADIUS,
			m_pGame->GetResourceManager()->GetMesh("Data/3D/sphere.obj"),
			mats[i%3], FALLING_SPHERE_RADIUS, cols[i%3]);

		m_FallingObjects.ReturnObjectToPool(nGO);
	}

	m_HUDBallsRemainingReference = new GameObject(this, "HUdRef", 0, 0, 1, m_pGame->GetResourceManager()->GetMesh("Data/3D/sphere.obj"), mats[1]);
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
