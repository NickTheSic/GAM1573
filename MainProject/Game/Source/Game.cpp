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
        delete bs;
    }
    m_Scenes.clear();

    delete m_ResourceManager;
    delete m_pPhysicsWorld;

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

    m_pPhysicsWorld = new PhysicsWorld2D(m_ResourceManager->GetShader("DebugDraw") );

    // Create our meshes.
	CreateNewBoxMesh("Box", vec2(1, 1));
	CreateNewBoxMesh("GroundBox", vec2(5, 2), vec2(0, 1.5));

    // Load our textures.
    m_ResourceManager->AddTexture("MegaMan", new Texture( "Data/Textures/Megaman.png" ));
	m_ResourceManager->AddTexture("Ground", new Texture("Data/Textures/Ground.png"));
	m_ResourceManager->AddTexture("CubeColours", new Texture("Data/Textures/CubeTexture.png"));
    m_ResourceManager->AddTexture("WaterTexture", new Texture("Data/Textures/Water.png"));

	fw::ShaderProgram* textShader = m_ResourceManager->GetShader("TextureShader");

	//Load Materials
	Material* MegamanMat = new Material(textShader, m_ResourceManager->GetTexture("MegaMan"));
	m_ResourceManager->AddMaterial("MegaMan", MegamanMat);

	Material* GroundMat = new Material(textShader, m_ResourceManager->GetTexture("Ground"));
	m_ResourceManager->AddMaterial("Ground", GroundMat);

	Material* ColourMat = new Material(textShader, m_ResourceManager->GetTexture("CubeColours"));
	m_ResourceManager->AddMaterial("CubeMaterial", ColourMat);

    m_ResourceManager->AddMaterial("WaterMaterial", new Material(textShader, m_ResourceManager->GetTexture("WaterTexture")));

	m_pPhysicsScene->Init(this, m_ResourceManager, false);
	m_pCubeScene->Init(this, m_ResourceManager, false);
	m_WaterScene->Init(this, m_ResourceManager, false);


    m_Scenes.push_back(m_pPhysicsScene);
    m_Scenes.push_back(m_pCubeScene);
    m_Scenes.push_back(m_WaterScene);

	BaseScene* loadedSceneOne = new BaseScene();
	loadedSceneOne->LoadFromFile("Data/JSON/SimpleB2D.json", this, false);
	m_Scenes.push_back(loadedSceneOne);

    m_nSceneNumber = 0;

	ActiveScene = m_Scenes[m_nSceneNumber];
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
            ActiveScene = m_Scenes[m_nSceneNumber];
			ActiveScene->ActivateScene();
		}
		if (iEvent->GetKeyCode() == 'O' && iEvent->GetState() == InputState::Pressed)
		{
			ActiveScene->DeactivateScene();
            m_nSceneNumber--;
            if (m_nSceneNumber < 0) m_nSceneNumber = m_Scenes.size() - 1;
            ActiveScene = m_Scenes[m_nSceneNumber];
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

    //Update the scenes
	// if (m_pPhysicsScene->GetIsActive())
	//	m_pPhysicsScene->Update(deltaTime);
	//
	//if (m_pCubeScene->GetIsActive())
	//	m_pCubeScene->Update(deltaTime);
	if (ActiveScene != nullptr)
		ActiveScene->Update(deltaTime);

    m_pPhysicsWorld->Update(deltaTime);

	if (currentSceneNumber != m_nSceneNumber)
	{
		//ChangeScene();
		if (m_nSceneNumber < 0)
			m_nSceneNumber = m_Scenes.size() - 1;

		if (m_nSceneNumber >= m_Scenes.size())
			m_nSceneNumber = 0;

		ActiveScene->DeactivateScene();
		ActiveScene = m_Scenes[m_nSceneNumber];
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

        Camera* cam = ActiveScene->GetCamera();
		if (cam)  m_pPhysicsWorld->DrawDebugData(&cam->GetViewMatrix(), &cam->GetProjectionMatrix());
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
	planeMesh->CreatePlane(size, vertcount, offset);

	m_ResourceManager->AddMesh(name, planeMesh);

	return planeMesh;
}

void Game::SetGLFlags(flagSize& newFlags)
{
	MyGLFlags = newFlags;

	(MyGLFlags & 1) ? glPolygonMode(GL_FRONT_AND_BACK, GL_LINE) : glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);
	(MyGLFlags & 2) ? glCullFace(GL_FRONT) : glCullFace(GL_BACK);
	(MyGLFlags & 4) ? glEnable(GL_DEPTH_TEST) : glDisable(GL_DEPTH_TEST);
}


void Game::ChangeGLPolygonMode()
{
	MyGLFlags = (MyGLFlags ^ 1);
	//In theory I can call SetGLFlags now and pass in this as a new flag
	//(MyGLFlags & 1) ? glPolygonMode(GL_FRONT_AND_BACK, GL_LINE) : glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);
	SetGLFlags(MyGLFlags);
}

void Game::ChangeGLCullMode()
{
	MyGLFlags = (MyGLFlags ^ 2);
	//In theory I can call SetGLFlags now and pass in this as a new flag
	//(MyGLFlags & 2) ? glCullFace(GL_FRONT) : glCullFace(GL_BACK);
	SetGLFlags(MyGLFlags);
}

void Game::ChangeGLDepthTest()
{
	MyGLFlags = (MyGLFlags ^ 4);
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

	ImGui::Text("Flags Number: %i", MyGLFlags);

	ImGui::End();
}
