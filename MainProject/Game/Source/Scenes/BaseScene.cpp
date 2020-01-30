#include "GamePCH.h"
#include "BaseScene.h"
#include "Base/ResourceManager.h"
#include "..//Game.h"
#include "GameObjects/GameObject.h"
#include "GameObjects/Camera.h"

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

void BaseScene::LoadFromFile(const char* filename)
{
	/*
	char* contents = LoadCompleteFile( filename, nullptr);

	cJSON* jRoot = cJSON_Parse(contents);

	cJSON* jGameObjectArray = cJSON_GetObjectItem(jRoot, "GameObjects");

	int numObjects = cJSON_GetArraySize(jGameObjectArray);
	for int i < numObjects
	{
		cJSON* jGameObject = get item in array;
	}


	cJSON_Delete(jRoot);

	delete[] contents;

*/

    char* contents = fw::LoadCompleteFile(filename, nullptr);

	cJSON* jRoot = cJSON_Parse(contents);

	cJSON* jGameObjectArray = cJSON_GetObjectItem(jRoot, "GameObjects");

	int numObjects = cJSON_GetArraySize(jGameObjectArray);
	for (int i = 0; i < numObjects; i++)
	{
		/*
			Get flags first, check if a camera, player or game object
			Get the name
			Get position
			Get rotation
			Get Scale

			Create the object with those variables
			dpenedning on the object, get the other things we might need
			Called components,
			Will have to rename somethings
		*/
	}


	cJSON_Delete(jGameObjectArray);
	cJSON_Delete(jRoot);

    delete[] contents;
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
