#include "GamePCH.h"
#include "BoxStacking.h"
#include "GameObjects/GameObject.h"
#include "GameObjects/Camera.h"
#include "Base/ResourceManager.h"
#include <sstream>

BoxStacking::BoxStacking()
{

}

BoxStacking::~BoxStacking()
{
    m_PhysicsBoxPool.ClearPool();
}

void BoxStacking::Init(Game* game, ResourceManager* pResourceManager, bool active)
{
    m_pGame = game;
    m_pPhysicsWorld = new fw::PhysicsWorld2D(pResourceManager->GetShader("DebugDraw"));
    ActiveCamera = new Camera(this, vec3(0, 10,-25), 50, 1 );
    
    for (int i = 0; i < 20; i++)
    {
        std::stringstream Name;
        Name << "Box: " << i;

        GameObject* pBox = new GameObject(this, Name.str() , vec3(0,i,0), vec3(0,0,0), vec3(1,1,1), pResourceManager->GetMesh("Box"), pResourceManager->GetMaterial("Ground"));
        pBox->CreatePhysicsBody(true);
        pBox->MakePhysicsBox(vec2(1, 1));
        pBox->Deactivate();
        m_PhysicsBoxPool.ReturnObjectToPool(pBox);
    }
    //Ground = AddGameObject(new GameObject(this, "Ground", vec3(0, -4, 0),vec3(0, -0, 0), vec3(1,1,1), groundMesh, pResourceManager->GetMaterial("Ground")));
    GameObject* pGround = new GameObject(this,"Ground", vec3(0, -4, 0), vec3(0, 0, 0), vec3(1,1,1), pResourceManager->GetMesh("GroundBox"), pResourceManager->GetMaterial("Ground"));
    pGround->CreatePhysicsBody(false);
    pGround->MakePhysicsBox(vec2(5, 1));
    m_pGameObjects.push_back(pGround);

    BaseScene::Init(game, pResourceManager, active);
}

void BoxStacking::Update(float delta)
{
    BaseScene::Update(delta);
    ImGuiDisplay();
}

void BoxStacking::Draw()
{
    BaseScene::Draw();
    
    m_pPhysicsWorld->DrawDebugData(&ActiveCamera->GetViewMatrix(), &ActiveCamera->GetProjectionMatrix());
}

void BoxStacking::ActivateScene()
{
    BaseScene::ActivateScene();

}

void BoxStacking::DeactivateScene()
{
    BaseScene::DeactivateScene();

}

void BoxStacking::ImGuiDisplay()
{
    ImGui::Begin("Box Stacking");
    for (int i = 0; i < m_PhysicsBoxPool.PoolSize(); i++)
    {
        ImGui::Text(m_PhysicsBoxPool[i]->GetName().c_str());
        ImGui::Text("Y: %f", m_PhysicsBoxPool[i]->GetPhysicsBody()->GetPosition().y);
    }
    ImGui::End();
}
