#include "GamePCH.h"

#include "Base/Mesh.h"
#include "WaterScene.h"
#include "Base/ResourceManager.h"
#include "Game.h"
#include "GameObjects/GameObject.h"
#include "GameObjects/Camera.h"
#include "GameObjects/WaterPlane.h"

using namespace fw;

WaterScene::WaterScene()
{
	angle = 0;
	SceneGLFlags = 4;
}

WaterScene::~WaterScene()
{

}

void WaterScene::Init(Game* game, ResourceManager* pResourceManager, bool active)
{
	m_pGame = game;

	int size = 40;
	float hsize = (float)size / 4.f;

	Mesh* plane = m_pGame->CreateNewPlaneMesh("Plane", vec2(30, 40), ivec2(size, size), vec2(hsize, hsize));

	m_pPlane = AddGameObject(new WaterPlane(this, "WaterPlane", vec3(0, 0, 0), vec3(0, 0, 0), vec3(1,1,1), plane, pResourceManager->GetMaterial("WaterMaterial")));

	ActiveCamera = new Camera(this, vec3(0, 10, -5));
	ActiveCamera->SetFollowObject(m_pPlane);

    BaseScene::Init(game, pResourceManager, active);
}

void WaterScene::Update(float delta)
{
	BaseScene::Update(delta);

	DrawImGui();

}

void WaterScene::OnEvent(fw::Event* pEvent)
{
    BaseScene::OnEvent(pEvent);
}

void WaterScene::Draw()
{
	//TODO: Come back here and change things
	BaseScene::Draw();
}

void WaterScene::ActivateScene()
{
	BaseScene::ActivateScene();
}

void WaterScene::DeactivateScene()
{
	BaseScene::DeactivateScene();
}

void WaterScene::DrawImGui()
{

}
