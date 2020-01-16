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

    m_pController = new PlayerController();
}

Game::~Game()
{
    delete m_pController;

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
    Mesh* m_pMeshBox = new Mesh();
    m_pMeshBox->CreateBox( vec2(1,1), vec2(0,0) );

    m_ResourceManager->AddMesh("Box", m_pMeshBox);

    // Load our textures.
    m_ResourceManager->AddTexture("MegaMan", new Texture( "Data/Textures/Megaman.png" ));
	Material* MegamanMat = new Material();
	MegamanMat->Init(m_ResourceManager->GetShader("TextureShader"), m_ResourceManager->GetTexture("MegaMan"));
	m_ResourceManager->AddMaterial("MegaMan", MegamanMat);

    m_pPhysicsScene->Init(this, m_ResourceManager);

    
    // Create our GameObjects.
   //m_pPlayer = new Player( this, m_ResourceManager->GetMesh("Box"), m_ResourceManager->GetShader("TextureShader"), m_ResourceManager->GetTexture("MegaMan"), vec2( 0, 0 ), 0, m_pController );
   //m_pCamera = new Camera( this, vec2( 0, 0 ), vec2( 1/5.0f, 1/5.0f ) );
   //
   //Ground = new GameObject(this,nullptr, nullptr,nullptr, vec3(0,-1) );
   //Ground->SetPhysicsBody(GetPhysicsWorld()->CreateBody(Ground->GetPosition(), 0, false, this));
   //Ground->GetPhysicsBody()->SetBox(Vector3(0, 0, 0));
}

void Game::OnEvent(Event* pEvent)
{
    m_pController->OnEvent( pEvent );
}

void Game::Update(float deltaTime)
{
    m_pImGuiManager->StartFrame( (float)m_pFramework->GetWindowWidth(), (float)m_pFramework->GetWindowHeight(), deltaTime );

    // Enable/disable V-Sync.
    if( m_pFramework->IsKeyDown( VK_F1 ) )
        wglSwapInterval( 0 );
    if( m_pFramework->IsKeyDown( VK_F2 ) )
        wglSwapInterval( 1 );

    // Update objects.
   //m_pPlayer->Update( deltaTime );
   //m_pCamera->Update( deltaTime );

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

    m_pImGuiManager->EndFrame();
}
