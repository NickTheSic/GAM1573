#include "GamePCH.h"
#include "CubeScene.h"
#include "Game.h"
#include "Base/ResourceManager.h"
#include "Base/Mesh.h"
#include "Base/Material.h"
#include "GameObjects/GameObject.h"
#include "GameObjects/Camera.h"

using namespace fw;

CubeScene::CubeScene()
{
    Rot = xAngle = yAngle = zAngle = 0;
	m_pCube = nullptr;
    SceneGLFlags = 4;
}

CubeScene::~CubeScene()
{
	
}

void CubeScene::Init(Game* game, ResourceManager* pResourceManager, bool active)
{
	m_pGame = game;

	Mesh* cube = m_pGame->CreateNewCubeMesh("CubeMesh", vec3(2.f, 2.f, 2.f));

	m_pCube = AddGameObject(new GameObject(this, "Cube", vec3(0, 0, 0), vec3(0, 0, 0), vec3(1, 1, 1), cube, pResourceManager->GetMaterial("CubeMaterial")));

	ActiveCamera = new Camera(this, vec3(5,0,0), 80,1);

    BaseScene::Init(game, pResourceManager, active);
}

void CubeScene::OnEvent(fw::Event* pEvent)
{
    BaseScene::OnEvent(pEvent);

    if (pEvent->GetType() == "InputEvent")
    {

    }
}

void CubeScene::ActivateScene()
{
	BaseScene::ActivateScene();

}

void CubeScene::Update(float delta)
{
    BaseScene::Update(delta);

    Rot = 1;
    xAngle = yAngle / zAngle;
    yAngle += 100 * delta;
    zAngle = delta * yAngle;

    if (m_pCube != nullptr && m_pCube->GetMesh() != nullptr)
    {
        //Rotation stopped working with new Matrix -- TODO Fix this
        (&m_pCube->GetMatrix())->Rotate(Rot, xAngle, yAngle, zAngle);
    }
}
