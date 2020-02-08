#include "GamePCH.h"

#include "Base/Mesh.h"
#include "WaterScene.h"
#include "Base/ResourceManager.h"
#include "Game.h"
#include "GameObjects/GameObject.h"
#include "GameObjects/Camera.h"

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
	float hsize = (float)size / 2.f;

	Mesh* plane = m_pGame->CreateNewPlaneMesh("Plane", vec2(20, 17), ivec2(size, size), vec2(0, 0));
	//Mesh* plane = m_pGame->CreateNewPlaneMesh("Plane", vec2(30, 15), ivec2(4, 9), vec2(0, 0)); //What was asked for in the homework page

	m_pPlane = AddGameObject(new GameObject(this, "Plane", vec3(0, 0, 0), vec3(0, 0, 0), vec3(0, 0, 0), plane, pResourceManager->GetMaterial("WaterMaterial")));

	ActiveCamera = new Camera(this, vec3(0, 10, -5));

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
	ImGui::Begin("Water Scene");

	//ImGui::DragFloat("Amplitude", &WATER_SCENE_AMPLITUDE, 0.25f); //Using a global variable in GamePCH since I'm not sure how else to add things to the shader

	ImGui::End();
}
