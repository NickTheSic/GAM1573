#include "GamePCH.h"
#include "BaseScene.h"
#include "..//Game.h"
#include "GameObjects/GameObject.h"

BaseScene::BaseScene()
{
    bIsActive = false;
    m_pGame = nullptr;
}

BaseScene::~BaseScene()
{

}

void BaseScene::Init(Game* game, bool active)
{
    m_pGame = game;
    bIsActive = active;
    bIsActive ? ActivateScene() : DeactivateScene();
}

void BaseScene::Draw()
{
}

void BaseScene::Update(float delta)
{
}

void BaseScene::ActivateScene()
{
    bIsActive = true;
    for (GameObject* go : m_pGameObjects)
    {
        go->SetActive(bIsActive);
    }
}

void BaseScene::DeactivateScene()
{
}

GameObject* BaseScene::AddGameObject(GameObject* NewGameObject)
{
    return nullptr;
}

void BaseScene::ClearObjects()
{
    for (GameObject* go : m_pGameObjects)
    {
        delete go;
        go = nullptr;
    }
    m_pGameObjects.clear();
}
