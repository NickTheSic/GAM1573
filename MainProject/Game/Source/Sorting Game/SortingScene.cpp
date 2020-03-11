#include "GamePCH.h"
#include "Base/ResourceManager.h"
#include "GameObjects/Camera.h"
#include "Game.h"
#include "SensorBlock.h"
#include "SortingConstants.h"
#include "SortingScene.h"

SortingScene::SortingScene()
{
	bIsActive = false;
	m_pGame = nullptr;
	ActiveCamera = nullptr;
	SetSceneGLFlags(6);

	for (int sb = 0; sb < 3; sb++) m_SensorBlocks[sb] = nullptr;
}

SortingScene::~SortingScene()
{
	m_FallingObjects.ClearPool();
}

void SortingScene::Init(Game* game, ResourceManager* pResourceManager, bool active)
{
	m_pGame = game;

	ActiveCamera = new Camera(this, vec3(0, 10, 20));

	m_pPhysicsWorld = new fw::PhysicsWorld2D(pResourceManager->GetShader("DebugDraw"), game->GetFramework());

	game->CreateNewBoxMesh("SensorBox", SENSOR_SIZE);

	//Load Async Populate Pool?
	m_Futures.push_back(std::async(std::launch::async, &SortingScene::PopulateFallingPool, this));

	//Load Async?
	m_Futures.push_back(std::async(std::launch::async, &SortingScene::CreateMainSensorBlocks, this));

	BaseScene::Init(game, pResourceManager, active);
}

void SortingScene::Update(float delta)
{
	BaseScene::Update(delta);
}

void SortingScene::PopulateFallingPool()
{
	for (int i = 0; i < NUM_FALL_OBJECTS; i++)
	{
		m_FallingObjects.ReturnObjectToPool(new GameObject(this, "AFallingObject", vec3(0, 0, 10), 0, 1,
			m_pGame->GetResourceManager()->GetMesh("Data/3D/sphere.obj"), nullptr));
	}
}

void SortingScene::CreateMainSensorBlocks()
{
	vec2 pos;
	pos.x = 0;
	pos.y = 0;
	for (char s = 0; s < 3; s++)
	{
		m_SensorBlocks[s] = new SensorBlock(this, "SensorBlock", pos, 0, 1, 
			m_pGame->GetResourceManager()->GetMesh("SensorBox"), 
			m_pGame->GetResourceManager()->GetMaterial("GreenMat"), s);

		m_pGameObjects.push_back(m_SensorBlocks[s]);

		pos.y += SENSOR_SIZE;
	}
}
