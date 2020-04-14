#include "GamePCH.h"

#include "Game.h"
#include "Base/ResourceManager.h"
#include "Base/Mesh.h"
#include "Base/Material.h"
#include "DemoScenes/DemoScene.h"
#include "GameObjects/GameObject.h"
#include "GameObjects/Camera.h"
#include "GameObjects/Player.h"
#include "GameObjects/PlayerController.h"
#include "Scenes/PhysicsScene.h"
#include "Scenes/CubeScene.h"
#include "Scenes/BaseScene.h"
#include "Scenes/WaterScene.h"
#include "Scenes/BoxStacking.h"
#include "Sorting Game/SortingScene.h"
#include <future>


using namespace fw;

Game::Game(Framework* pFramework)
: GameCore( pFramework )
{
    m_pImGuiManager = nullptr;

    //m_pPhysicsScene = new PhysicsScene();
	//
	//m_pCubeScene = new CubeScene();
	//
	//m_WaterScene = new WaterScene();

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

    delete m_pSoundPlayer;

    delete m_pImGuiManager;
}

void Game::Init()
{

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
	//CreateNewCircleMesh("Box", 1, 6);
	CreateNewBoxMesh("GroundBox", vec2(5, 2), vec2(0, 1));
	//CreateNewCircleMesh("GroundBox", 2, 36);

    m_pSoundPlayer = new SoundPlayer();
    m_ResourceManager->AddSound("SFX1", m_pSoundPlayer->LoadSound("Data/Wav/SFX1.wav"));
	m_ResourceManager->AddSound("SFX2", m_pSoundPlayer->LoadSound("Data/Wav/sfx2.wav"));
	m_ResourceManager->AddSound("SFX3", m_pSoundPlayer->LoadSound("Data/Wav/sfx3.wav"));

#define RMADDT(Name, Path) m_ResourceManager->AddTexture(Name, new Texture(Path));
    // Load our textures.
    m_ResourceManager->AddTexture("MegaMan", new Texture( "Data/Textures/Megaman.png" ));
	m_ResourceManager->AddTexture("Ground", new Texture("Data/Textures/Ground.png"));
	m_ResourceManager->AddTexture("CubeColours", new Texture("Data/Textures/CubeTexture.png"));
    m_ResourceManager->AddTexture("WaterTexture", new Texture("Data/Textures/Water.png"));
    m_ResourceManager->AddTexture("GreenTexture", new Texture("Data/Textures/green.png"));
	m_ResourceManager->AddTexture("redTexture", new Texture("Data/Textures/red.png"));
	m_ResourceManager->AddTexture("blueTexture", new Texture("Data/Textures/blue.png"));
	m_ResourceManager->AddTexture("Concrete", new Texture("Data/Textures/Concrete.png"));
	m_ResourceManager->AddTexture("Spikes", new Texture("Data/Textures/Spikes.png"));
	//RMADDT("Spike", "Data/Textures/spikes1.png");

#undef RMADDT

	fw::ShaderProgram* textShader = m_ResourceManager->GetShader("TextureShader");

	//Load Materials
	Material* MegamanMat = new Material(textShader, m_ResourceManager->GetTexture("MegaMan"));
	m_ResourceManager->AddMaterial("Megaman", MegamanMat);
	Material* GroundMat = new Material(textShader, m_ResourceManager->GetTexture("Ground"));
    m_ResourceManager->AddMaterial("Ground", GroundMat);
	Material* ColourMat = new Material(textShader, m_ResourceManager->GetTexture("CubeColours"));
	m_ResourceManager->AddMaterial("CubeMaterial", ColourMat);
    m_ResourceManager->AddMaterial("WaterMaterial", new Material(m_ResourceManager->GetShader("WaterShader"), m_ResourceManager->GetTexture("WaterTexture")));
    m_ResourceManager->AddMaterial("GreenMat", new Material(m_ResourceManager->GetShader("TextureShader"), m_ResourceManager->GetTexture("GreenTexture")));
	m_ResourceManager->AddMaterial("RedMat", new Material(textShader, m_ResourceManager->GetTexture("redTexture")));
	m_ResourceManager->AddMaterial("BlueMat", new Material(textShader, m_ResourceManager->GetTexture("blueTexture")));
	m_ResourceManager->AddMaterial("Concrete", new Material(textShader, m_ResourceManager->GetTexture("Concrete")));
	m_ResourceManager->AddMaterial("Spikes", new Material(textShader, m_ResourceManager->GetTexture("Spikes")));

	PhysicsScene* m_pPhysicsScene = new PhysicsScene;
	m_pPhysicsScene->Init(this, m_ResourceManager, false);
	CubeScene* m_pCubeScene = new CubeScene;
	m_pCubeScene->Init(this, m_ResourceManager, false);
	WaterScene* m_WaterScene = new WaterScene;
	m_WaterScene->Init(this, m_ResourceManager, false);
	
	m_Scenes["PhysicsScene"] = m_pPhysicsScene;
	m_SceneNames.push_back("PhysicsScene");
	
	m_Scenes["CubeScene"] = m_pCubeScene;
	m_SceneNames.push_back("CubeScene");
	
	m_Scenes["WaterScene"] = m_WaterScene;
	m_SceneNames.push_back("WaterScene");
	
    BaseScene* pStackScene = new BoxStacking();
    pStackScene->Init(this, m_ResourceManager, false);
    m_Scenes["StackingScene"] = pStackScene;
    m_SceneNames.push_back("StackingScene");

#if ASYNC
    m_Futures.push_back(std::async(std::launch::async, &Game::LoadJsonLoadedScene, this, "Data/JSON/SimpleB2D.json", "Loaded Simple Scene", 4));
    m_Futures.push_back(std::async(std::launch::async, &Game::LoadJsonLoadedScene, this, "Data/JSON/SlopesB2D.json", "Loaded Slope Scene", 0));

#else
	LoadJsonLoadedScene("Data/JSON/SimpleB2D.json", "Loaded SimpleB2D Scene", 2);
	LoadJsonLoadedScene("Data/JSON/SlopesB2D.json", "Loaded SlopesB2D Scene", 2);
#endif
    LoadObjectLoadedScene("Data/3D/cube.obj", "Loaded Cube");
    LoadObjectLoadedScene("Data/3D/sphere.obj", "Loaded Sphere");
	LoadObjectLoadedScene("Data/3D/InverseSphere.obj", "InverseSphere");
    //LoadObjectLoadedScene("Data/3D/Stat.obj", "Loaded Statue");

	DemoScene* Demoscene = new DemoScene();
	Demoscene->Init(this, m_ResourceManager, true);
	m_Scenes["Demo Scene"] = Demoscene;
	m_SceneNames.push_back("Demo Scene");

	BaseScene* sortGame = new SortingScene();
	sortGame->Init(this, m_ResourceManager, false);
	m_Scenes["Sorting Game"] = sortGame;
	m_SceneNames.push_back("Sorting Game");

    m_nSceneNumber = (int)m_Scenes.size() - 1;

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
            if (m_nSceneNumber < 0) m_nSceneNumber = (int)m_Scenes.size() - 1;
            ActiveScene = m_Scenes[m_SceneNames[m_nSceneNumber]];
			ActiveScene->ActivateScene();
		}
        //if (iEvent->GetKeyCode() == 'L' && iEvent->GetState() == InputState::Pressed)
        //{
		//	ChangeGLPolygonMode();
        //}
		//if (iEvent->GetKeyCode() == 'K' && iEvent->GetState() == InputState::Pressed)
		//{
		//	ChangeGLCullMode();
		//}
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

	//ImGuiDisplayInformation(); // My imgui function. This is where my data will be displayed to not clutter up Update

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
			m_nSceneNumber = (int)m_Scenes.size() - 1;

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
    //float red = rand() % 100;
    //red /= 100;
    //float blue = rand() % 100;
    //blue /= 100;
    //float green = rand() % 100;
    //green /= 100;
    //glClearColor(red, green, blue, 0.f);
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

Mesh* Game::CreateNewCircleMesh(const char* name, float radius, float segments, ColorByte col)
{
	Mesh* circleMesh = new Mesh();
	circleMesh->CreateCircle(radius, segments, col);

	m_ResourceManager->AddMesh(name, circleMesh);

	return circleMesh;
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

	ImGui::Begin("Notice: Marks");

	ImGui::Text("These scenes are worth marks:");
	ImGui::Text("These aren't fully complete but exists:");

	if (ImGui::Button("Json Loading 1"))
	{
		ActiveScene->DeactivateScene();
		ActiveScene = m_Scenes["Loaded SimpleB2D Scene"];
		ActiveScene->ActivateScene();
	}			 

	if (ImGui::Button("Json Loading 2"))
	{
		ActiveScene->DeactivateScene();
		ActiveScene = m_Scenes["Loaded SlopesB2D Scene"];
		ActiveScene->ActivateScene();
	}

	if (ImGui::Button("Sorting Scene 2D"))
	{
		ActiveScene->DeactivateScene();
		ActiveScene = m_Scenes["Sorting Game"];
		ActiveScene->ActivateScene();
	}

	ImGui::End();

}

void Game::LoadObjectLoadedScene(const char* filename, const char* levelName, vec3 scale)
{
    BaseScene* pLoadingMeshScene = new BaseScene();

    Mesh* pLoadedMesh = new Mesh();

    pLoadedMesh->LoadObjectFromFile(filename);
    m_ResourceManager->AddMesh(filename, pLoadedMesh);

    pLoadingMeshScene->Init(this, m_ResourceManager, false);

    pLoadingMeshScene->AddGameObject(new GameObject(pLoadingMeshScene, levelName, vec3(0, 0, 0), vec3(0, 3, 0), scale, pLoadedMesh, m_ResourceManager->GetMaterial("GreenMat")));

    m_Scenes[levelName] = pLoadingMeshScene;
    m_SceneNames.push_back(levelName);

}

void Game::LoadJsonLoadedScene(const char* filename, const char* scenename, flagSize sceneFlags)
{

	BaseScene* loadedSceneOne = new BaseScene();
	loadedSceneOne->LoadFromFile(filename, this, false);
	loadedSceneOne->SetSceneGLFlags(sceneFlags);

#if ASYNC
	std::lock_guard<std::mutex> lock(MeshLock);
#endif
	m_Scenes[scenename] = loadedSceneOne;
	m_SceneNames.push_back(scenename);

}


