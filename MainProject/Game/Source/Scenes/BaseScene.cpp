#include "GamePCH.h"
#include "BaseScene.h"
#include "Base/ResourceManager.h"
#include "..//Game.h"
#include "GameObjects/GameObject.h"

BaseScene::BaseScene()
{
    bIsActive = false;
    m_pGame = nullptr;
	ActiveCamera = nullptr;
}

BaseScene::~BaseScene()
{
	for (GameObject* go : m_pGameObjects)
	{
		SafeDelete(go);
	}
	m_pGameObjects.clear();

	SafeDelete(ActiveCamera);
}

void BaseScene::Init(Game* game, ResourceManager* pResourceManager,bool active)
{
    m_pGame = game;
    bIsActive = active;
    bIsActive ? ActivateScene() : DeactivateScene();
}

void BaseScene::Draw()
{
	for (GameObject* go : m_pGameObjects)
	{
		if (go->GetActive())
			go->Draw(ActiveCamera);
	}
}

void BaseScene::Update(float delta)
{
	for (GameObject* go : m_pGameObjects)
	{
		if (go->GetActive())
			go->Update(delta);
	}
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
	bIsActive = false;
	for (GameObject* go : m_pGameObjects)
	{
		go->SetActive(bIsActive);
	}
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
