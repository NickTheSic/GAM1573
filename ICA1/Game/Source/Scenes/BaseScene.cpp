#include "GamePCH.h"

#include "BaseScene.h"
#include "Base/Mesh.h"
#include "Base/VertexFormat.h"
#include "GameObjects/Camera.h"
#include "GameObjects/GameObject.h"
#include "Events/GameEvents.h"
#include "Light.h"

BaseScene::BaseScene(Game* pGame)
: m_pGame( pGame )
, m_pPhysicsWorld( nullptr )
, m_pCamera( nullptr )
{
}

BaseScene::~BaseScene()
{
    delete m_pCamera;

    for( GameObject* object : m_Objects )
    {
        delete object;
    }
    delete m_Light;
    delete m_pPhysicsWorld;
    
}

void BaseScene::Init()
{
    m_Light = new Light( vec3(1), vec3(0,1,0));
}

void BaseScene::OnEvent(fw::Event* pEvent)
{
    if( pEvent->GetType() == "CollisionEvent" )
    {
        fw::CollisionEvent* pCollision = (fw::CollisionEvent*)pEvent;

        GameObject* pA = (GameObject*)pCollision->GetObjectA();
        GameObject* pB = (GameObject*)pCollision->GetObjectB();

        pA->OnCollision( pB, pCollision->GetPosition(), pCollision->GetNormal() );
        pB->OnCollision( pA, pCollision->GetPosition(), pCollision->GetNormal() * -1 );
    }

    if( pEvent->GetType() == "RemoveFromSceneEvent" )
    {
        RemoveFromSceneEvent* pRemoveFromSceneEvent = (RemoveFromSceneEvent*)pEvent;

        GameObject* pGameObject = pRemoveFromSceneEvent->GetGameObject();

        pGameObject->RemoveFromSceneAndReturnToPool();
    }
}

void BaseScene::Reset()
{
    for( int i=0; i<m_Objects.size(); i++ )
    {
        m_Objects[i]->Reset();
    }
}

void BaseScene::Update(float deltaTime)
{
    if (m_pPhysicsWorld != nullptr)
        m_pPhysicsWorld->Update( deltaTime );

    for( GameObject* object : m_Objects )
    {
        object->Update( deltaTime );
    }

    ImGui::Begin("Light");
    ImGui::DragFloat3("Pos", &m_Light->LightPosition[0], 0.2f);
    ImGui::ColorEdit3("Color", &m_Light->Color[0]);
    ImGui::End();

    m_pCamera->Update( deltaTime );
}

void BaseScene::Draw()
{
    //std::sort(m_Objects.begin(), m_Objects.end(), &BaseScene::ZOrder);

    for( GameObject* object : m_Objects )
    {
        object->Draw( m_pCamera, m_Light);
    }
}

GameObject* BaseScene::AddObjectToScene(GameObject* pObj)
{
    assert( std::find( m_Objects.begin(), m_Objects.end(), pObj ) == m_Objects.end() ); // Object isn't already in list.

    m_Objects.push_back( pObj );

    return pObj;
}

bool BaseScene::IsInScene(GameObject* pObj)
{
    if( std::find( m_Objects.begin(), m_Objects.end(), pObj ) != m_Objects.end() )
        return true;

    return false;
}

void BaseScene::RemoveObjectFromScene(GameObject* pObj)
{
    assert( std::find( m_Objects.begin(), m_Objects.end(), pObj ) != m_Objects.end() ); // Object is in list.

    // Remove object.
    auto it = std::find( m_Objects.begin(), m_Objects.end(), pObj );
    if( it != m_Objects.end() )
    {
        m_Objects.erase( it );
    }

    assert( std::find( m_Objects.begin(), m_Objects.end(), pObj ) == m_Objects.end() ); // Object isn't still in the list.
}

bool BaseScene::ZOrder(GameObject* goA,GameObject* goB)
{
    mat4* view = m_pCamera->GetView();

    vec3 vA = *view * goA->GetPosition();
    vec3 vB = *view * goB->GetPosition();


    if (vA.z < vB.z)
        return 1;

    return 0;
}
