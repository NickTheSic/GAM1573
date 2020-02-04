#include "GamePCH.h"

#include "Game.h"
#include "Base/Mesh.h"
#include "Scenes/BaseScene.h"
#include "Base/Material.h"
#include "GameObjects/Camera.h"
#include "GameObjects/GameObject.h"

using namespace fw;

GameObject::GameObject(BaseScene* pScene, std::string name, vec3 pos, vec3 rot, vec3 scale, Mesh* pMesh, Material* pMaterial)
: m_pScene( pScene )
, Name (name)
, m_pMesh( pMesh )
, m_pMaterial ( pMaterial )
, m_Position( pos )
, m_pPhysicsBody (nullptr)
{
    bIsActive = false;
    //m_pMesh->m_EditableWorldMat.CreateSRT(vec3(1, 1, 1), vec3(1, 1, 1), position);
    if (m_pMesh != nullptr) m_pMesh->m_EditableWorldMat.CreateSRT(1, 0, pos);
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

void GameObject::CreatePhysicsBody(bool isDynamic)
{
	m_pPhysicsBody = m_pScene->GetGame()->GetPhysicsWorld()->CreateBody(m_Position, 0, isDynamic, this);
	
}

void GameObject::ApplyForce(vec3 dir, float force, vec3 origin)
{
    if (m_pPhysicsBody) m_pPhysicsBody->AddForce(dir * force, origin, true);
}

void GameObject::MakeBox(vec3 size)
{
	m_pPhysicsBody->SetBox(size);
}

bool GameObject::IsColliding(GameObject* pOtherGameObject)
{
    //float radii = m_Radius + pOtherGameObject->m_Radius;
    //if( (m_Position - pOtherGameObject->m_Position).Length() < radii )
    //    return true;
	//
    return false;
}

void GameObject::OnCollision(GameObject* pOtherGameObject)
{
}