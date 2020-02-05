#include "GamePCH.h"
#include "WaterScene.h"
#include "Base/ResourceManager.h"
#include "Game.h"
#include "GameObjects/GameObject.h"
#include "GameObjects/Camera.h"
#include "Base/Mesh.h"

using namespace fw;

WaterScene::WaterScene()
{
	angle = 0;
	SceneGLFlags = 1;
}

WaterScene::~WaterScene()
{

}

void WaterScene::Init(Game* game, ResourceManager* pResourceManager, bool active)
{
	m_pGame = game;

	int size = 10;
	float hsize = (float)size / 2.f;

	Mesh* plane = m_pGame->CreateNewPlaneMesh("Plane", vec2(13, 9), ivec2(size + 9, size - 4), vec2(-hsize, -hsize));

	m_pPlane = AddGameObject(new GameObject(this, "Plane", vec3(0, 0, 0), vec3(0, 0, 0), vec3(0, 0, 0), plane, pResourceManager->GetMaterial("WaterMaterial")));

	ActiveCamera = new Camera(this, vec3(0, 0, -size), vec2(1.f / 5, 1.f / 5));
}

void WaterScene::Update(float delta)
{
	BaseScene::Update(delta);
}

void WaterScene::OnEvent(fw::Event* pEvent)
{
	if (pEvent->GetType() == "InputEvent")
	{
	//InputEvent* iEvent = (InputEvent*)pEvent;
	//if (iEvent->GetKeyCode() == 'W')
	//{
	//	mat4* MoveMat = &ActiveCamera->GetViewMatrix(); 
	//	vec3 pos = ActiveCamera->GetPosition();
	//	pos.z += 10;
	//	MoveMat->CreateLookAtView(pos, Vector3(0, 1, 0), Vector3(0, 0, 0));
	//}
	//if (iEvent->GetKeyCode() == 'S')
	//{
	//	mat4* MoveMat = &ActiveCamera->GetViewMatrix();
	//	vec3 pos = ActiveCamera->GetPosition();
	//	pos.z -= 10;
	//	MoveMat->CreateLookAtView(pos, Vector3(0, 1, 0), Vector3(0, 0, 0));
	//}
	}
}

void WaterScene::ActivateScene()
{
	BaseScene::ActivateScene();

    //These are the settings that I want for the water scene
	//glEnable(GL_DEPTH_TEST);
	//glEnable(GL_CULL_FACE);

	//SceneGLFlags = 1;
	//m_pGame->SetGLFlags(SceneGLFlags);
	//glCullFace(GL_FRONT); //The mesh is backwards so I will have to change the mesh
	//glPolygonMode(GL_FRONT_AND_BACK, GL_LINE); // Make it show lines off the bat
}

void WaterScene::DeactivateScene()
{
	BaseScene::DeactivateScene();
	//glCullFace(GL_BACK);
}
