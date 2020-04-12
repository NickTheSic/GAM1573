#include "GamePCH.h"
#include "DemoScene.h"
#include "Base/ResourceManager.h"
#include "GameObjects/Camera.h"
#include "GameObjects/GameObject.h"
#include "Game.h"

#include "Particle System/ParticleEmmiter.h"
#include "Particle System/ParticleRenderer.h"

#include "Animation/TweenFuncs.h"
#include "TweenObject.h"

DemoScene::DemoScene()
{
	SceneGLFlags = 8;
}

DemoScene::~DemoScene()
{
	delete DrawOnHUDTest;
	//delete m_HUDCamera;
	delete m_ParticleRenderer;
	delete m_ParticleEmmiter;
}

void DemoScene::Init(Game* game, ResourceManager* pResourceManager, bool active)
{
	m_pGame = game;

	ActiveCamera = new Camera(this, vec3(0, 10, -10), 100, 1.0);
	ActiveCamera->SetLookAtView(vec3(0, 10, 0));

	m_HUDCamera = new Camera(this, vec3(0, 0, -10));
	m_HUDCamera->SetOrthographicProjection(-3.0f, 3.0f, -3.0f, 3.0f);

	//m_FBO = new fw::FBODefinition(width, height, 1, 100, true);

	Material* mat = pResourceManager->GetMaterial("RedMat");
	Mesh* mesh = pResourceManager->GetMesh("Box");

	DrawOnHUDTest = new GameObject(this, "HUD Test", vec3(-1,1,0), vec3(0), vec3(1), mesh, mat);

	GameObject* Go1 = new GameObject(this, "Parent", vec3(0, 10, 0), vec3(0), vec3(1), mesh, mat);
	Go1->m_TweenObj = new TweenObject(10.0f,-5.0f,2.0f, &Go1->GetPositionPointer()->y);
	Go1->m_TweenObj->m_TweenFunc = &TweenFunc_ElasticEaseOut;

	GameObject* Go2 = new GameObject(this, "Child", vec3(2, 5, 0), vec3(0), vec3(1), mesh, mat);
	Go2->SetParent(Go1);

	m_pGameObjects.push_back(Go1);
	m_pGameObjects.push_back(Go2);

	m_ParticleRenderer = new ParticleRenderer(MaxParticles);
	m_ParticleEmmiter  = new ParticleEmmiter(m_ParticleRenderer);
	m_ParticleEmmiter->material = mat;

}

void DemoScene::Update(float delta)
{
	BaseScene::Update(delta);
	ImGuiDisplay();

	m_ParticleRenderer->ClearRenderer();
	m_ParticleEmmiter->Update(delta);
}

void DemoScene::Draw()
{
	//m_FBO->Bind();
	BaseScene::Draw();
	
	DrawOnHUDTest->Draw(m_HUDCamera, m_Light);
	m_ParticleRenderer->Draw(m_HUDCamera, nullptr, m_pGame->GetResourceManager()->GetMaterial("RedMat"), m_Light);
	//m_ParticleEmmiter->Draw(ActiveCamera, m_Light);
	//m_FBO->Unbind();
}

void DemoScene::ImGuiDisplay()
{
	ImGui::Begin("Testing");

	ImGui::Text("For tweening, FBO and other testing stuff");

	if (ImGui::Button("Emit"))
	{
		m_ParticleEmmiter->Emit(1);
	}

	ImGui::End();

}
