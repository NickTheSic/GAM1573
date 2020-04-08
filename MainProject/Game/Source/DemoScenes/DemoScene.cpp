#include "GamePCH.h"
#include "DemoScene.h"
#include "Base/ResourceManager.h"
#include "GameObjects/Camera.h"
#include "Game.h"

DemoScene::DemoScene()
{
	m_CircPos = 0;
	SceneGLFlags = 8;
}

DemoScene::~DemoScene()
{

}

void DemoScene::Init(Game* game, ResourceManager* pResourceManager, bool active)
{
	m_pGame = game;

	ActiveCamera = new Camera(this, vec3(0, 10, -10), 100, 1.0);
	ActiveCamera->SetLookAtView(vec3(0, 10, 0));

	//m_FBO = new fw::FBODefinition(width, height, 1, 100, true);

	Material* mat = pResourceManager->GetMaterial("RedMat");
	Mesh* mesh = pResourceManager->GetMesh("Box");

	GameObject* Go1 = new GameObject(this, "Parent", vec3(0, 10, 0), vec3(0), vec3(1), mesh, mat);

	GameObject* Go2 = new GameObject(this, "Child", vec3(2, 5, 0), vec3(0), vec3(1), mesh, mat);
	Go2->SetParent(Go1);

	m_pGameObjects.push_back(Go1);
	m_pGameObjects.push_back(Go2);

}

void DemoScene::Update(float delta)
{
	BaseScene::Update(delta);
	ImGuiDisplay();

	m_CircPos += delta;

	//for (GameObject* g : m_pGameObjects)
	{
		vec3 pos = m_pGameObjects[0]->GetPosition();
		pos.x *= cosf(m_CircPos);
		pos.y *= sinf(m_CircPos);
		m_pGameObjects[0]->SetPosition(pos);
	}
}

void DemoScene::Draw()
{
	//m_FBO->Bind();
	BaseScene::Draw();
	//m_FBO->Unbind();
}

void DemoScene::ImGuiDisplay()
{
	ImGui::Begin("Testing");

	ImGui::Text("For tweening, FBO and other testing stuff");

	ImGui::End();
}
