#include "GamePCH.h"
#include "BaseScene.h"
#include "Base/Light.h"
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

    SceneGLFlags = 6;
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

	for (Light* l : m_Light)
	{
		SafeDelete(l);
	}
	m_Light.clear();

	SafeDelete(m_HUDCamera);

	SafeDelete(ActiveCamera);

	SafeDelete(m_FBO);
}

void BaseScene::Init(Game* game, ResourceManager* pResourceManager,bool active)
{
    m_pGame = game;
    bIsActive = active;
    bIsActive ? ActivateScene() : DeactivateScene();
	int width, height;
	width = m_pGame->GetFramework()->GetWindowWidth();
	height = m_pGame->GetFramework()->GetWindowHeight();

	//m_FBO = new fw::FBODefinition(width, height, 1,100,true);

    if (ActiveCamera == nullptr) ActiveCamera = new Camera(this, vec3(0, 0, -5));
	
	if (m_Light.size() < 3)
	{
		int s = 3 - m_Light.size();
		for (int i = 0; i < s; i++)
		{
			m_Light.push_back(new Light); //Add up to 3 lights since we will need them
		}
	}

}

void BaseScene::Draw()
{
	assert(ActiveCamera != nullptr);
	for (GameObject* go : m_pGameObjects)
	{
		if (go->GetActive())
			go->Draw(ActiveCamera, m_Light);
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
        {
            go->Update(delta);
        }
	}

    if (ActiveCamera)
    {
        ActiveCamera->Update(delta);
    }

    if (m_pPhysicsWorld)
    {
        m_pPhysicsWorld->Update(delta);
		PhysicsDebugImGui();
    }

		ImGui::Begin("Light");
		for (int i = 0; i < m_Light.size(); i++)
		{
			ImGui::DragFloat3("Pos" + i, &m_Light[i]->LightPosition[0], 0.2f);
			ImGui::ColorEdit3("Color"+i, &m_Light[i]->Color[0]);
			ImGui::DragFloat("Radius" + i, &m_Light[i]->Radius);
			if (ImGui::Button("Active" + i))
			{
				m_Light[i]->bIsActive = !m_Light[i]->bIsActive;
			}
		}
		ImGui::End();
}

void BaseScene::Reset()
{
	for (auto g : m_pGameObjects)
	{
		g->Reset();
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
		TODO("Clean up")

		cJSON* jObject = cJSON_GetArrayItem(jGameObjectArray, i);

		/*
		"Name":	
		"Pos":	
		"Rot":	
		"Scale":
		"Flags":
		*/

		//cJSON* jPosition = cJSON_GetObjectItem(jObject, "Pos");
		cJSON* jRot = cJSON_GetObjectItem(jObject, "Rot");
		cJSON* jScale = cJSON_GetObjectItem(jObject, "Scale");

		std::string Name = cJSON_GetObjectItem(jObject, "Name")->valuestring;

		vec3 pos = jsonVec3(jObject, "Pos");
		vec3 rot = jsonVec3(jRot);
		vec3 scale = jsonVec3(jScale);

		cJSON* jFlagArray = cJSON_GetObjectItem(jObject, "Flags");
		//std::vector<std::string> FlagVector;
		std::string Flag;
		int flagSize = cJSON_GetArraySize(jFlagArray);
		//for (int flags = 0; flags < flagSize; flags++)
		if (flagSize >= 1)
		{
				Flag = cJSON_GetArrayItem(jFlagArray,0)->valuestring;
		}
		if (Flag == "Camera-Main")
		{
			ActiveCamera = new Camera(this, pos);
		}
		else if (Flag == "Camera-Hud")
		{

		}
		else if (Flag == "Player")
		{
			//
			//    /*
			//    	"Name":	"Player",
			//	"Pos":	[0, 0, 0],
			//	"Rot":	[0, 0, 0],
			//	"Scale":	[1, 1, 1],
			//	"Flags":	["Player"],
			//	"Components":	[{
			//			"Type":	"2D Collision Object",
			//			"PrefabComponentID":	0,
			//			"Offset":	[0, 0],
			//			"PrimitiveType":	"Box",
			//			"Static":	0,
			//			"FixedRotation":	0,
			//			"Density":	1,
			//			"IsSensor":	0,
			//			"Friction":	0.20000000298023224,
			//			"Restitution":	0
			//		}, {
			//			"Type":	"Sprite",
			//			"PrefabComponentID":	0,
			//			"Material":	"Megaman",
			//			"Texture":	"Data/Textures/Megaman.png",
			//			"Shader":	"Shader_Texture",
			//			"Color":	[255, 255, 255, 255]
			//		}]
			//    */
			cJSON* jComponents = cJSON_GetObjectItem(jObject, "Components");
			cJSON* jSprite = cJSON_GetArrayItem(jComponents, 1);
			std::string MaterialName = cJSON_GetObjectItem(jSprite, "Material")->valuestring;
			//Create Player
			Mesh* mesh = GetGame()->GetResourceManager()->GetMesh("Box");
			Material* mat = GetGame()->GetResourceManager()->GetMaterial(MaterialName);
			m_pGameObjects.push_back(new Player(this, mesh, mat, pos, 0, nullptr ));  
			
		}
		else
		{
			TODO("Not the way I should be doing this")
			cJSON* jComponents = cJSON_GetObjectItem(jObject, "Components");

			TODO("Change This")
			fw::OutputMessage("Nick, please update this gosh darn JSON loading\n");

			//Check type first before assuming
			cJSON* jSprite = cJSON_GetArrayItem(jComponents, 1);
			if (jSprite != nullptr)
			{
				cJSON* jmaterial = cJSON_GetObjectItem(jSprite, "Material");
				std::string MaterialName = jmaterial->valuestring;

				Material* mat = GetGame()->GetResourceManager()->GetMaterial(MaterialName);
				Mesh* mesh = GetGame()->GetResourceManager()->GetMesh("Box");
				m_pGameObjects.push_back(new GameObject(this, cJSON_GetObjectItem(jObject, "Name")->valuestring, pos,rot, scale, mesh, mat));
			}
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
		go->Activate();
        //go->SetActive(bIsActive);
    }

	m_pGame->SetGLFlags(SceneGLFlags);

}

void BaseScene::DeactivateScene()
{
	bIsActive = false;
	for (GameObject* go : m_pGameObjects)
	{
		go->Deactivate();
	}
}

GameObject* BaseScene::AddGameObject(GameObject* NewGameObject)
{
    m_pGameObjects.push_back(NewGameObject);
    return NewGameObject;
}

void BaseScene::RemoveGameObject(GameObject* pObj)
{
	assert(std::find(m_pGameObjects.begin(), m_pGameObjects.end(), pObj) != m_pGameObjects.end()); // Object is in list.

	// Remove object.
	auto it = std::find(m_pGameObjects.begin(), m_pGameObjects.end(), pObj);
	if (it != m_pGameObjects.end())
	{
		m_pGameObjects.erase(it);
	}

	assert(std::find(m_pGameObjects.begin(), m_pGameObjects.end(), pObj) == m_pGameObjects.end()); // Object isn't still in the list.

}

bool BaseScene::IsInScene(GameObject* pObj)
{
	if (std::find(m_pGameObjects.begin(), m_pGameObjects.end(), pObj) != m_pGameObjects.end())
		return true;

	return false;
}

void BaseScene::PhysicsDebugImGui()
{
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

vec3 BaseScene::jsonVec3(cJSON* reference)
{
	//This function could cause issues
	//I know how it should be used but it still might fail
	assert(cJSON_GetArraySize(reference) > 0);

	//Uses the reference and returns the vec3
	return vec3((float)cJSON_GetArrayItem(reference, 0)->valuedouble, (float)cJSON_GetArrayItem(reference, 1)->valuedouble, (float)cJSON_GetArrayItem(reference, 2)->valuedouble);
}

vec3 BaseScene::jsonVec3(cJSON* ref, std::string itemName)
{
	//This function could cause issues
	//I know how it should be used but it still might fail
	cJSON* vec3Array = cJSON_GetObjectItem(ref, itemName.c_str());
	if (vec3Array == nullptr)
	{
		assert(false);
		return vec3();
	}
	//Uses the object to get the object and then get the vec3
	return vec3((float)cJSON_GetArrayItem(vec3Array, 0)->valuedouble, (float)cJSON_GetArrayItem(vec3Array, 1)->valuedouble, (float)cJSON_GetArrayItem(vec3Array, 2)->valuedouble);
}

void BaseScene::ClearObjects()
{
    for (GameObject* go : m_pGameObjects)
    {
		SafeDelete(go);
    }
    m_pGameObjects.clear();
}

Game* BaseScene::GetGame()
{
	return m_pGame;
}
