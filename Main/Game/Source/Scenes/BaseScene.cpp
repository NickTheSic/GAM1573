#include "GamePCH.h"
#include "BaseScene.h"
#include "Base/ResourceManager.h"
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

void BaseScene::Init(Game* game, ResourceManager* pResourceManager, bool active)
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
    m_pGameObjects.push_back(NewGameObject);
    return NewGameObject;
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

Game* BaseScene::GetGame()
{
	return m_pGame;
}
