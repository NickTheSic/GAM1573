#include "GamePCH.h"
#include "Base/ResourceManager.h"
#include "Game.h"
#include "SortingConstants.h"
#include "SortingScene.h"

SortingScene::SortingScene()
{
	bIsActive = false;
	m_pGame = nullptr;
	ActiveCamera = nullptr;
	SetSceneGLFlags(6);
}

SortingScene::~SortingScene()
{
}

void SortingScene::Init(Game* game, ResourceManager* pResourceManager, bool active)
{

	m_pPhysicsWorld = new fw::PhysicsWorld2D(pResourceManager->GetShader("DebugDraw"), game->GetFramework());

	game->CreateNewBoxMesh("SensorBox", SENSOR_SIZE);

	

	//Load Async Populate Pool?
	PopulateFallingPool();

	BaseScene::Init(game, pResourceManager, active);
}

void SortingScene::PopulateFallingPool()
{
	for (int i = 0; i < NUM_FALL_OBJECTS; i++)
	{
		m_FallingObjects.ReturnObjectToPool(new GameObject(this, "AFallingObject", vec3(0, 0, 100), 0, 1,
			m_pGame->GetResourceManager()->GetMesh("Data/3D/sphere.obj"), nullptr));
	}
}
