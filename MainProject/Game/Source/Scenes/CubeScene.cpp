#include "GamePCH.h"
#include "CubeScene.h"
#include "Game.h"
#include "Base/ResourceManager.h"
#include "Base/Mesh.h"
#include "Base/Material.h"
#include "GameObjects/GameObject.h"
#include "GameObjects/Camera.h"

CubeScene::CubeScene()
{

}

CubeScene::~CubeScene()
{
	
}

void CubeScene::Init(Game* game, ResourceManager* pResourceManager, bool active)
{
	m_pGame = game;

	Mesh* cube = m_pGame->CreateNewCubeMesh("CubeMesh", vec3(1, 1, 1));

	m_pCube = AddGameObject(new GameObject(this, cube, pResourceManager->GetMaterial("CubeMaterial"), vec3(0, 0, 0)));

	ActiveCamera = new Camera(this, vec3(5, 0, 5), vec2(1.f / 5, 1.f / 5));
}

void CubeScene::OnEvent(fw::Event* pEvent)
{

}

void CubeScene::ActivateScene()
{
	BaseScene::ActivateScene();
	glEnable(GL_DEPTH_TEST);
}

void CubeScene::Update(float delta)
{
    BaseScene::Update(delta);

}
