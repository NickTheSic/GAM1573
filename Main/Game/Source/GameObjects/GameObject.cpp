#include "GamePCH.h"

#include "Game.h"
#include "Base/Mesh.h"
#include "Base/Material.h"
#include "GameObjects/Camera.h"
#include "GameObjects/GameObject.h"

using namespace fw;

GameObject::GameObject(BaseScene* pScene, Mesh* pMesh, Material* pMaterial, vec3 position)
: m_pScene( pScene )
, m_pMesh( pMesh )
, m_pMaterial ( pMaterial )
, m_Position( position )
, m_Radius( 2 )
, m_pPhysicsBody (nullptr)
{
}

GameObject::~GameObject()
{
    SafeDelete(m_pPhysicsBody);
}

void GameObject::Update(float deltaTime)
{
    if (m_pPhysicsBody != nullptr)
    {
        vec3 bodyPos = m_pPhysicsBody->GetPosition();
        SetPosition(bodyPos);
    }
}

void GameObject::Draw(Camera* pCamera)
{
	if( m_pMesh != 0 )
        m_pMesh->Draw( pCamera, m_Position, m_pMaterial );
}

bool GameObject::IsColliding(GameObject* pOtherGameObject)
{
    float radii = m_Radius + pOtherGameObject->m_Radius;
    if( (m_Position - pOtherGameObject->m_Position).Length() < radii )
        return true;

    return false;
}

void GameObject::OnCollision(GameObject* pOtherGameObject)
{
}