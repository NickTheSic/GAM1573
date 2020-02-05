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

	Mesh* cube = m_pGame->CreateNewCubeMesh("CubeMesh", vec3(0.8f, 2.f, 1.3f));

	m_pCube = AddGameObject(new GameObject(this, "Cube", vec3(0, 0, 0), vec3(0, 0, 0), vec3(0, 0, 0), cube, pResourceManager->GetMaterial("CubeMaterial")));

	ActiveCamera = new Camera(this, vec3(5,0,0), 80,1);
}

void CubeScene::OnEvent(fw::Event* pEvent)
{
    if (pEvent->GetType() == "InputEvent")
    {
       // InputEvent* iEvent = (InputEvent*)pEvent;
       // if (iEvent->GetKeyCode() == 'W')
       // {
       //     vec3 pos = ActiveCamera->GetPosition();
       //     pos.z += 0.01;
       //     ActiveCamera->SetPosition(pos);
       // }
      // InputEvent* pIE = (InputEvent*)pEvent;
      // int x = pIE->GetPosition().x;
      // int y = pIE->GetPosition().y;
      // //x -= prevX;
      // //y -= prevY;
      // m_pCube->GetMesh()->m_EditableWorldMat.Rotate(1, x /200, y/200 , 1);
       //prevX = x;
       //prevY = y;
    }
}

void CubeScene::ActivateScene()
{
	BaseScene::ActivateScene();
	//glEnable(GL_DEPTH_TEST);
	//glEnable(GL_CULL_FACE);
    //SceneGLFlags = 4;
   // m_pGame->SetGLFlags(SceneGLFlags);
	//glCullFace(GL_BACK);
}

void CubeScene::Update(float delta)
{
    BaseScene::Update(delta);

    Rot = 1;
    xAngle = yAngle / zAngle;
    yAngle += 100 * delta;
    zAngle = delta * yAngle;

    if (m_pCube != nullptr && m_pCube->GetMesh() != nullptr) 
		m_pCube->GetMesh()->m_EditableWorldMat.Rotate(Rot, xAngle, yAngle, zAngle);
}
