#include "GamePCH.h"
#include "BoxStacking.h"
#include "GameObjects/GameObject.h"
#include "Base/ResourceManager.h"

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

    for (int i = 0; i < 20; i++)
    {
        GameObject* pBox = new GameObject(this, "Box", vec3(), vec3(), vec3(), pResourceManager->GetMesh("MegaMan"), pResourceManager->GetMaterial("MegaMan"));
        pBox->CreatePhysicsBody(true);
        m_PhysicsBoxPool.ReturnObjectToPool(pBox);
    }
    BaseScene::Init(game, pResourceManager, active);
}

void BoxStacking::Update(float delta)
{
    BaseScene::Update(delta);
}

void BoxStacking::ActivateScene()
{
    BaseScene::ActivateScene();

}

void BoxStacking::DeactivateScene()
{
    BaseScene::DeactivateScene();

}
