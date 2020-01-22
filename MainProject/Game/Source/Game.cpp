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


using namespace fw;

Game::Game(Framework* pFramework)
: GameCore( pFramework )
{
    m_pImGuiManager = nullptr;

    m_pPhysicsScene = new PhysicsScene();

    m_ResourceManager = new ResourceManager();
}

Game::~Game()
{
    delete m_pPhysicsScene;

    delete m_ResourceManager;
    delete m_pPhysicsWorld;

    delete m_pImGuiManager;
}

void Game::Init()
{
    m_pImGuiManager = new ImGuiManager();
    m_pImGuiManager->Init();

    m_pPhysicsWorld = new PhysicsWorld2D();

    // Turn on v-sync.
    wglSwapInterval( 1 );

    // Create our shaders.
    m_ResourceManager->AddShader("TextureShader", new ShaderProgram("Data/Shaders/texture.vert", "Data/Shaders/texture.frag"));

    // Create our meshes.
	CreateNewBoxMesh("Box", vec2(1, 1));

    // Load our textures.
    m_ResourceManager->AddTexture("MegaMan", new Texture( "Data/Textures/Megaman.png" ));
	m_ResourceManager->AddTexture("Ground", new Texture("Data/Textures/Ground.png"));

	//Load Materials
	Material* MegamanMat = new Material();
	MegamanMat->Init(m_ResourceManager->GetShader("TextureShader"), m_ResourceManager->GetTexture("MegaMan"));
	m_ResourceManager->AddMaterial("MegaMan", MegamanMat);

	Material* GroundMat = new Material();
	GroundMat->Init(m_ResourceManager->GetShader("TextureShader"), m_ResourceManager->GetTexture("Ground"));
	m_ResourceManager->AddMaterial("Ground", GroundMat);

	m_pPhysicsScene->Init(this, m_ResourceManager);

	//glEnable(GL_DEPTH_TEST);

}

void Game::OnEvent(Event* pEvent)
{
    //m_pController->OnEvent( pEvent );
	m_pPhysicsScene->OnEvent(pEvent);
}

void Game::Update(float deltaTime)
{
    m_pImGuiManager->StartFrame( (float)m_pFramework->GetWindowWidth(), (float)m_pFramework->GetWindowHeight(), deltaTime );

    // Enable/disable V-Sync.
    if( m_pFramework->IsKeyDown( VK_F1 ) )
        wglSwapInterval( 0 );
    if( m_pFramework->IsKeyDown( VK_F2 ) )
        wglSwapInterval( 1 );

    //Update the scenes
	m_pPhysicsScene->Update(deltaTime);

    m_pPhysicsWorld->Update(deltaTime);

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
	m_pPhysicsScene->Draw();

    m_pImGuiManager->EndFrame();
}

Mesh* Game::CreateNewBoxMesh(const char* name, const vec2& size, const vec2& offset)
{
	Mesh* m_pMeshBox = new Mesh();
	m_pMeshBox->CreateBox(size, offset);

	m_ResourceManager->AddMesh(name, m_pMeshBox);

	return m_pMeshBox;
}
