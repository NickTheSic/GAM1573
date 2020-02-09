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
    m_ObjectMatrix.CreateSRT(scale, rot, pos);

    bIsActive = false;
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
	//TODO: Change how draw works
    if (m_pMesh != 0)
    {
        m_pMesh->Draw(pCamera, this, m_pMaterial);
    }
}

void GameObject::OnEvent(fw::Event* pEvent)
{

}

void GameObject::CreatePhysicsBody(bool isDynamic)
{
	m_pPhysicsBody = m_pScene->GetPhysicsWorld()->CreateBody(m_Position, 0, isDynamic, this);
}

void GameObject::ApplyForce(vec3 dir, float force, vec3 origin)
{
    if (m_pPhysicsBody)
    {
        m_pPhysicsBody->AddForce(dir * force, origin, true);
    }
}

void GameObject::MakeBox(vec3 size)
{
	m_pPhysicsBody->SetBox(size);
}

bool GameObject::IsColliding(GameObject* pOtherGameObject)
{

    return false;
}

void GameObject::OnCollision(GameObject* pOtherGameObject)
{
}

void GameObject::ObjectPoolOwner(ObjectPool<GameObject*>* owningPool)
{
    m_OwningPool = owningPool;
}
