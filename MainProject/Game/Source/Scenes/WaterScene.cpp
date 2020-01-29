#include "GamePCH.h"
#include "WaterScene.h"
#include "Base/ResourceManager.h"
#include "Game.h"
#include "GameObjects/GameObject.h"
#include "GameObjects/Camera.h"
#include "Base/Mesh.h"

WaterScene::WaterScene()
{
	angle = 0;
}

WaterScene::~WaterScene()
{

}

void WaterScene::Init(Game* game, ResourceManager* pResourceManager, bool active)
{
	m_pGame = game;

	Mesh* plane = m_pGame->CreateNewPlaneMesh("Plane", vec2(10, 10), ivec2(5, 5), vec2(-2.5, -2.5));

	m_pPlane = AddGameObject(new GameObject(this, plane, pResourceManager->GetMaterial("CubeMaterial"), vec3(0, 0, 0)));

	ActiveCamera = new Camera(this, vec3(0, 0, -10), vec2(1.f / 5, 1.f / 5));
}

void WaterScene::Update(float delta)
{
	BaseScene::Update(delta);
}

void WaterScene::OnEvent(fw::Event* pEvent)
{

}

void WaterScene::ActivateScene()
{
	BaseScene::ActivateScene();

}

void WaterScene::DeactivateScene()
{
	BaseScene::DeactivateScene();

}
