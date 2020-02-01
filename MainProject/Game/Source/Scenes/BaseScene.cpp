#include "GamePCH.h"
#include "BaseScene.h"
#include "Base/ResourceManager.h"
#include "..//Game.h"
#include "GameObjects/GameObject.h"
#include "GameObjects/Camera.h"
#include "GameObjects/Player.h"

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

void BaseScene::LoadFromFile(const char* filename, Game* game, bool active)
{
	m_pGame = game;
	bIsActive = active;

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


		cJSON* jObject = cJSON_GetArrayItem(jGameObjectArray, i);

		/*
		"Name":	
		"Pos":	
		"Rot":	
		"Scale":
		"Flags":
		*/

		cJSON* jFlag = cJSON_GetObjectItem(jObject, "Flags");
		cJSON* jPosition = cJSON_GetObjectItem(jObject, "Pos");

		cJSON* jXPos = cJSON_GetArrayItem(jPosition, 0);
		cJSON* jYPos = cJSON_GetArrayItem(jPosition, 1);
		cJSON* jZPos = cJSON_GetArrayItem(jPosition, 2);

		vec3 pos(jXPos->valueint, jYPos->valueint, jZPos->valueint);

		if (jFlag->valuestring == "Camera-Main")
		{
			//Create Camera
			ActiveCamera = new Camera(this, pos, vec2(5, 5));
		}

		else if (jFlag->string == "Player")
		{
			//Create Player
			Mesh* mesh = GetGame()->GetResourceManager()->GetMesh("Box");
			Material* mat = GetGame()->GetResourceManager()->GetMaterial("Megaman");
			m_pGameObjects.push_back(new Player(this, mesh, mat, pos, 0, nullptr ));  
		}

		else if (jFlag->string == "")
		{
			//create empty GO, might just make it an else statement?
		}

		else
		{

		}

		//cJSON_Delete(jXPos);
		//cJSON_Delete(jYPos);
		//cJSON_Delete(jZPos);
		//cJSON_Delete(jFlag);
		//cJSON_Delete(jObject);

	}


	//cJSON_Delete(jGameObjectArray);
	//cJSON_Delete(jRoot);
	//
    //delete[] contents;


	bIsActive ? ActivateScene() : DeactivateScene();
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
