 #include "GamePCH.h"

#include "Game.h"
#include "Base/ResourceManager.h"
#include "Base/Mesh.h"
#include "Base/Material.h"
#include "GameObjects/GameObject.h"
#include "GameObjects/Camera.h"
#include "GameObjects/Player.h"
#include "GameObjects/PlayerController.h"
#include "Scenes/PhysicsScene.h"
#include "Scenes/CubeScene.h"
#include "Scenes/BaseScene.h"
#include "Scenes/WaterScene.h"
#include "Scenes/BoxStacking.h"


using namespace fw;

Game::Game(Framework* pFramework)
: GameCore( pFramework )
{
    m_pImGuiManager = nullptr;

    m_pPhysicsScene = new PhysicsScene();

	m_pCubeScene = new CubeScene();

	m_WaterScene = new WaterScene();

	ActiveScene = nullptr;

    m_ResourceManager = new ResourceManager();

	m_nSceneNumber = 0;
}

Game::~Game()
{
    for (auto bs : m_Scenes)
    {
        delete bs.second;
    }
    m_Scenes.clear();

    delete m_ResourceManager;

    delete m_pImGuiManager;
}

void Game::Init()
{
	//glEnable(GL_CULL_FACE);

    m_pImGuiManager = new ImGuiManager();
    m_pImGuiManager->Init();

    // Turn on v-sync.
    wglSwapInterval( 1 );

    // Create our shaders.
    m_ResourceManager->AddShader("TextureShader", new ShaderProgram("Data/Shaders/texture.vert", "Data/Shaders/texture.frag"));
    m_ResourceManager->AddShader("DebugDraw", new ShaderProgram("Data/Shaders/Box2DDebug.vert", "Data/Shaders/Box2DDebug.frag"));
    m_ResourceManager->AddShader("WaterShader", new ShaderProgram("Data/Shaders/water.vert", "Data/Shaders/water.frag"));

    // Create our meshes.
	CreateNewBoxMesh("Box", vec2(1, 1));
	CreateNewBoxMesh("GroundBox", vec2(5, 2), vec2(0, 1));

    // Load our textures.
    m_ResourceManager->AddTexture("MegaMan", new Texture( "Data/Textures/Megaman.png" ));
	m_ResourceManager->AddTexture("Ground", new Texture("Data/Textures/Ground.png"));
	m_ResourceManager->AddTexture("CubeColours", new Texture("Data/Textures/CubeTexture.png"));
    m_ResourceManager->AddTexture("WaterTexture", new Texture("Data/Textures/Water.png"));

	fw::ShaderProgram* textShader = m_ResourceManager->GetShader("TextureShader");

	//Load Materials
	Material* MegamanMat = new Material(textShader, m_ResourceManager->GetTexture("MegaMan"));
	m_ResourceManager->AddMaterial("Megaman", MegamanMat);

	Material* GroundMat = new Material(textShader, m_ResourceManager->GetTexture("Ground"));
	m_ResourceManager->AddMaterial("Ground", GroundMat);

	Material* ColourMat = new Material(textShader, m_ResourceManager->GetTexture("CubeColours"));
	m_ResourceManager->AddMaterial("CubeMaterial", ColourMat);

    m_ResourceManager->AddMaterial("WaterMaterial", new Material(m_ResourceManager->GetShader("WaterShader"), m_ResourceManager->GetTexture("WaterTexture")));

	m_pPhysicsScene->Init(this, m_ResourceManager, false);
	m_pCubeScene->Init(this, m_ResourceManager, false);
	m_WaterScene->Init(this, m_ResourceManager, false);


	m_Scenes["PhysicsScene"] = m_pPhysicsScene;
	m_SceneNames.push_back("PhysicsScene");

	m_Scenes["CubeScene"] = m_pCubeScene;
	m_SceneNames.push_back("CubeScene");

	m_Scenes["WaterScene"] = m_WaterScene;
	m_SceneNames.push_back("WaterScene");

	BaseScene* loadedSceneOne = new BaseScene();
	loadedSceneOne->LoadFromFile("Data/JSON/SimpleB2D.json", this, false);
	m_Scenes["LoadedScene1"] = loadedSceneOne;
	m_SceneNames.push_back("LoadedScene1");

    BaseScene* pStackScene = new BoxStacking();
    pStackScene->Init(this, m_ResourceManager, false);
    m_Scenes["StackingScene"] = pStackScene;
    m_SceneNames.push_back("StackingScene");
    
    //Making test ladoing scene;
    BaseScene* pLoadingCubeMesh = new BaseScene();

    Mesh* pLoadCube = new Mesh();
    pLoadCube->LoadObjectFromFile("Data/3D/cube.obj");
    m_ResourceManager->AddMesh("LoadedCube", pLoadCube);

    pLoadingCubeMesh->Init(this, m_ResourceManager, false);

    pLoadingCubeMesh->AddGameObject(new GameObject(pLoadingCubeMesh, "LoadedCube", vec3(0, 0, 0), vec3(0, 3, 0), vec3(1, 1, 1), pLoadCube, GroundMat));

    m_Scenes["LoadedCube"] = pLoadingCubeMesh;
    m_SceneNames.push_back("LoadedCube");
    //End test loading

        //Making test ladoing scene;
    BaseScene* pLoadingSphereMesh = new BaseScene();

    Mesh* pLoadSphere = new Mesh();
    pLoadSphere->LoadObjectFromFile("Data/3D/sphere.obj");
    m_ResourceManager->AddMesh("LoadedSphere", pLoadSphere);

    pLoadingSphereMesh->Init(this, m_ResourceManager, false);

    pLoadingSphereMesh->AddGameObject(new GameObject(pLoadingSphereMesh, "LoadedSphere", vec3(0, 0, 0), vec3(0, 3, 0), vec3(1, 1, 1), pLoadSphere, ColourMat));

    m_Scenes["Loaded Sphere"] = pLoadingSphereMesh;
    m_SceneNames.push_back("Loaded Sphere");
    //End test loading

    m_nSceneNumber = 0;

	ActiveScene = m_Scenes[m_SceneNames[m_nSceneNumber]];
	ActiveScene->ActivateScene();

}

void Game::OnEvent(Event* pEvent)
{
	if (pEvent->GetType() == "InputEvent")
	{
		InputEvent* iEvent = (InputEvent*)pEvent;
		
		if (iEvent->GetKeyCode() == 'P' && iEvent->GetState() == InputState::Pressed)
		{
			ActiveScene->DeactivateScene();
            m_nSceneNumber++;
            if (m_nSceneNumber >= m_Scenes.size()) m_nSceneNumber = 0;
            ActiveScene = m_Scenes[m_SceneNames[m_nSceneNumber]];
			ActiveScene->ActivateScene();
		}
		if (iEvent->GetKeyCode() == 'O' && iEvent->GetState() == InputState::Pressed)
		{
			ActiveScene->DeactivateScene();
            m_nSceneNumber--;
            if (m_nSceneNumber < 0) m_nSceneNumber = m_Scenes.size() - 1;
            ActiveScene = m_Scenes[m_SceneNames[m_nSceneNumber]];
			ActiveScene->ActivateScene();
		}
        if (iEvent->GetKeyCode() == 'L' && iEvent->GetState() == InputState::Pressed)
        {
			ChangeGLPolygonMode();
        }
		if (iEvent->GetKeyCode() == 'K' && iEvent->GetState() == InputState::Pressed)
		{
			ChangeGLCullMode();
		}
	}
    //m_pController->OnEvent( pEvent );
	//m_pPhysicsScene->OnEvent(pEvent);
	m_pImGuiManager->OnEvent(pEvent);
	ActiveScene->OnEvent(pEvent);
}

void Game::Update(float deltaTime)
{
	int currentSceneNumber = m_nSceneNumber;
    m_pImGuiManager->StartFrame( (float)m_pFramework->GetWindowWidth(), (float)m_pFramework->GetWindowHeight(), deltaTime );

	ImGuiDisplayInformation(); // My imgui function. This is where my data will be displayed to not clutter up Update

    // Enable/disable V-Sync.
    if( m_pFramework->IsKeyDown( VK_F1 ) )
        wglSwapInterval( 0 );
    if( m_pFramework->IsKeyDown( VK_F2 ) )
        wglSwapInterval( 1 );

    //Update the active scene
	if (ActiveScene != nullptr)
		ActiveScene->Update(deltaTime);

	if (currentSceneNumber != m_nSceneNumber)
	{
		//ChangeScene();
		if (m_nSceneNumber < 0)
			m_nSceneNumber = m_Scenes.size() - 1;

		if (m_nSceneNumber >= m_Scenes.size())
			m_nSceneNumber = 0;

		ActiveScene->DeactivateScene();
		ActiveScene = m_Scenes[m_SceneNames[m_nSceneNumber]];
		ActiveScene->ActivateScene();
	}
}

void Game::Draw()
{
    // Setup the values we will clear to, then actually clear the color and depth buffers.
    glClearColor( 0.0f, 0.0f, 0.4f, 0.0f ); // dark blue
    glClear( GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT );

    // Enable alpha blending.
    glEnable( GL_BLEND );
    glBlendFunc( GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA );

    // Draw our game objects.
    //m_pPlayer->Draw( m_pCamera );
    if (ActiveScene != nullptr)
    {
        ActiveScene->Draw();
    }

    m_pImGuiManager->EndFrame();
}

Mesh* Game::CreateNewBoxMesh(const char* name, const vec2& size, const vec2& offset)
{
	Mesh* m_pMeshBox = new Mesh();
	m_pMeshBox->CreateBox(size, offset);

	m_ResourceManager->AddMesh(name, m_pMeshBox);

	return m_pMeshBox;
}

Mesh* Game::CreateNewCubeMesh(const char* name, const vec3& size)
{
	Mesh* cubeMesh = new Mesh();
	cubeMesh->CreateCube(size);

	m_ResourceManager->AddMesh(name, cubeMesh);

	return cubeMesh;
}

Mesh* Game::CreateNewPlaneMesh(const char* name, const vec2& size, const ivec2& vertcount, const vec2& offset)
{
	Mesh* planeMesh = new Mesh();
	planeMesh->CreateZPlane(size, vertcount, offset);

	m_ResourceManager->AddMesh(name, planeMesh);

	return planeMesh;
}

void Game::SetGLFlags(flagSize& newFlags)
{
	MyGLFlags = newFlags;

	(MyGLFlags & 1) ? glPolygonMode(GL_FRONT_AND_BACK, GL_LINE) : glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);
	(MyGLFlags & 2) ? glCullFace(GL_FRONT) : glCullFace(GL_BACK);
	(MyGLFlags & 4) ? glEnable(GL_DEPTH_TEST) : glDisable(GL_DEPTH_TEST);
    (MyGLFlags & 8) ? glDisable(GL_CULL_FACE) : glEnable(GL_CULL_FACE);
}


void Game::ChangeGLPolygonMode()
{
	MyGLFlags = (MyGLFlags ^ 1);
	SetGLFlags(MyGLFlags);
}

void Game::ChangeGLCullMode()
{
	MyGLFlags = (MyGLFlags ^ 2);
	SetGLFlags(MyGLFlags);
}

void Game::ChangeGLDepthTest()
{
	MyGLFlags = (MyGLFlags ^ 4);
	SetGLFlags(MyGLFlags);
}

void Game::ChangeCullEnabled()
{
	MyGLFlags = (MyGLFlags ^ 8);
	SetGLFlags(MyGLFlags);
}

void Game::ImGuiDisplayInformation()
{
	ImGui::Begin("Game Debug");

	ImGui::InputInt("Scene", &m_nSceneNumber);

	if (ImGui::Button("(L) Change Polygon Mode"))
	{
		ChangeGLPolygonMode();
	}

	if (ImGui::Button("(K) Change Cull Face"))
	{
		ChangeGLCullMode();
	}

	if (ImGui::Button("Change Depth Test"))
	{
		ChangeGLDepthTest();
	}

	if (ImGui::Button("Change Cull Face Enabled"))
	{
		ChangeCullEnabled();
	}

	ImGui::Text("Flags Number: %i", MyGLFlags);

	ImGui::End();

	ImGui::Begin("Scene Selection");

	int nameIndex = 0;
	for (std::string name : m_SceneNames)
	{
		const char* n = name.c_str();
		if (ImGui::Button(n))
		{
			m_Scenes[n];
			m_nSceneNumber = nameIndex;
		}

		nameIndex++; //Increment it after we check
	}

	ImGui::End();
}
