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

    //  m_pPhysicsWorld = new PhysicsWorld2D(m_ResourceManager->GetShader("DebugDraw") );
}

BaseScene::~BaseScene()
{
	for (GameObject* go : m_pGameObjects)
	{
		SafeDelete(go);
	}
	m_pGameObjects.clear();

    SafeDelete(m_pPhysicsWorld);

	SafeDelete(ActiveCamera);
}

void BaseScene::Init(Game* game, ResourceManager* pResourceManager,bool active)
{
    m_pGame = game;
    bIsActive = active;
    bIsActive ? ActivateScene() : DeactivateScene();

    if (ActiveCamera == nullptr) ActiveCamera = new Camera(this, vec3(0, 1, -5));
}

void BaseScene::Draw()
{
	assert(ActiveCamera != nullptr);

	for (GameObject* go : m_pGameObjects)
	{
		if (go->GetActive())
			go->Draw(ActiveCamera);
	}
	
    if (m_pPhysicsWorld) 
    {
        m_pPhysicsWorld->DrawDebugData(&ActiveCamera->GetViewMatrix(), &ActiveCamera->GetProjectionMatrix());
    }
}

void BaseScene::Update(float delta)
{
	for (GameObject* go : m_pGameObjects)
	{
		if (go->GetActive())
			go->Update(delta);
	}

    if (ActiveCamera)
    {
        ActiveCamera->Update(delta);
    }

    if (m_pPhysicsWorld)
    {
        m_pPhysicsWorld->Update(delta);
    }
}

void BaseScene::OnEvent(fw::Event* pEvent)
{
	for (GameObject* go : m_pGameObjects)
	{
        if (go->GetActive()) 
        {
            go->OnEvent(pEvent);
        }
	}

    if (ActiveCamera)
    {
        ActiveCamera->OnEvent(pEvent);
    }
}

void BaseScene::LoadFromFile(const char* filename, Game* game, bool active)
{
	m_pGame = game;
	bIsActive = active;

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

		cJSON* jPosition = cJSON_GetObjectItem(jObject, "Pos");

		std::string Name = cJSON_GetObjectItem(jObject, "Name")->valuestring;

		vec3 pos(cJSON_GetArrayItem(jPosition, 0)->valuedouble, cJSON_GetArrayItem(jPosition, 1)->valuedouble, cJSON_GetArrayItem(jPosition, 2)->valuedouble);

		if (Name == "Main Camera")
		{
			//Create Camera
			ActiveCamera = new Camera(this, pos);
		}

		else if (Name == "Player")
		{
			//Create Player
			Mesh* mesh = GetGame()->GetResourceManager()->GetMesh("Box");
			Material* mat = GetGame()->GetResourceManager()->GetMaterial("MegaMan");
			m_pGameObjects.push_back(new Player(this, mesh, mat, pos, 0, nullptr ));  
		}

		else if (Name == "Ground")
		{
			//create empty GO, might just make it an else statement?
		}

		else
		{

		}

	}

	cJSON_Delete(jRoot);
	
    delete[] contents;


	bIsActive ? ActivateScene() : DeactivateScene();
}

void BaseScene::ActivateScene()
{
	glEnable(GL_CULL_FACE); 

    bIsActive = true;
    for (GameObject* go : m_pGameObjects)
    {
        go->SetActive(bIsActive);
    }

	m_pGame->SetGLFlags(SceneGLFlags);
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

void BaseScene::RemoveGameObject(GameObject* removedObject)
{
    //assert(std::find<GameObject*>S(m_pGameObjects.begin(), m_pGameObjects.end(), removedObject) != false); //Objects exist
    //
    //auto it = std::find<GameObject*>(m_pGameObjects.begin, m_pGameObjects.end(), removedObject);
    //
    //
    //assert() //Object still exists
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
