#include "GamePCH.h"
#include "Game.h"
#include "BoxStacking.h"
#include "GameObjects/GameObject.h"
#include "GameObjects/Camera.h"
#include "Base/ResourceManager.h"
#include <sstream>

BoxStacking::BoxStacking()
{
    SceneGLFlags = 0;

    m_TestActivateTimer = 0;
}

BoxStacking::~BoxStacking()
{
    m_PhysicsBoxPool.ClearPool();
}

void BoxStacking::Init(Game* game, ResourceManager* pResourceManager, bool active)
{
    m_pGame = game;
    m_pPhysicsWorld = new fw::PhysicsWorld2D(pResourceManager->GetShader("DebugDraw"), game->GetFramework());
    ActiveCamera = new Camera(this, vec3(0, 0,-15), 50, 1 );
    
    for (int i = 0; i < 21; i++)
    {
        std::stringstream Name;
        Name << "Box: " << i;

        GameObject* pBox = new GameObject(this, Name.str(), vec3((i%3) - 1, 25, 0), vec3(0, 0, 0), vec3(1, 1, 1), pResourceManager->GetMesh("Box"), pResourceManager->GetMaterial("Megaman"));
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

    m_TestActivateTimer += delta;
    if (m_TestActivateTimer >= 9)
    {
        m_TestActivateTimer = 0;
        PlaceBox();
    }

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

void BoxStacking::PlaceBox()
{
    if (m_PhysicsBoxPool.PoolSize() > 0)
    {
        m_pGameObjects.push_back(m_PhysicsBoxPool.GetObjectFromPool());
    }
}

void BoxStacking::ImGuiDisplay()
{
    ImGui::Begin("Box Stacking(Object Pool)");
    for (int i = 0; i < m_PhysicsBoxPool.PoolSize(); i++)
    {
        ImGui::Text(m_PhysicsBoxPool[i]->GetName().c_str());
        ImGui::Text("Active: %d", m_PhysicsBoxPool[i]->GetActive());
        ImGui::Text("Y: %f", m_PhysicsBoxPool[i]->GetPhysicsBody()->GetPosition().y);
    }
    ImGui::End();


    ImGui::Begin("Box Stacking(In Game)");
    if (ImGui::Button("Send Box"))
    {
        PlaceBox();
    }

    if (ImGui::Button("Return Box"))
    {


    }

    for (int i = 0; i < m_pGameObjects.size(); i++)
    {
        ImGui::Text(m_pGameObjects[i]->GetName().c_str());
        ImGui::Text("Active: %d", m_pGameObjects[i]->GetActive());
        ImGui::Text("Physics Y: %f", m_pGameObjects[i]->GetPhysicsBody()->GetPosition().y);
        ImGui::Text("Object Y: %f", m_pGameObjects[i]->GetPosition().y);
    }
    ImGui::End();


    ImGui::Begin("Box2D Debug Draw");
    if (ImGui::Button("Debug Active"))
    {
        fw::PhysicsWorld2D* pWorld = dynamic_cast<fw::PhysicsWorld2D*>(m_pPhysicsWorld);
        if (pWorld)
        {
            pWorld->SetDoesDebug(true);
        }
    }
    if (ImGui::Button("Debug Deactivate"))
    {
        fw::PhysicsWorld2D* pWorld = dynamic_cast<fw::PhysicsWorld2D*>(m_pPhysicsWorld);
        if (pWorld)
        {
            pWorld->SetDoesDebug(false);
        }
    }
    ImGui::End();

}
