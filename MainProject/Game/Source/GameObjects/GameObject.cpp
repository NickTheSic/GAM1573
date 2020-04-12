#include "GamePCH.h"

#include "Game.h"
#include "Base/Light.h"
#include "Base/Mesh.h"
#include "Scenes/BaseScene.h"
#include "Base/Material.h"
#include "Base/ObjectPool.h"
#include "GameObjects/Camera.h"
#include "GameObjects/GameObject.h"
#include "DemoScenes/TweenObject.h"

using namespace fw;

GameObject::GameObject(BaseScene* pScene, std::string name, vec3 pos, vec3 rot, vec3 scale, Mesh* pMesh, Material* pMaterial)
    : m_pScene(pScene)
    , Name(name)
    , m_pMesh(pMesh)
    , m_pMaterial(pMaterial)
    , m_Position(pos)
    , m_pPhysicsBody(nullptr)
{
    m_InitialPosition = pos;
    m_InitialRotation = rot;
    m_InitialScale = scale;
    m_Rotation = rot;
    m_Scale = scale;
    m_Position = pos;

    m_ObjectMatrix.CreateSRT(scale, rot, pos);

    bIsActive = false;
}

GameObject::~GameObject()
{
    SafeDelete(m_pPhysicsBody);
    SafeDelete(m_TweenObj);
}

mat4 GameObject::GetMartix()
{
	return m_ObjectMatrix;
}

void GameObject::SetMaterial(Material* mat)
{
    m_pMaterial = mat;
}

void GameObject::Update(float deltaTime)
{
    //TODO NOTE: This is temporry
    TODO("Change this later");
    if (m_Position.y < -100) Reset();

    if (m_pPhysicsBody != nullptr)
    {
        if (m_TweenObj != nullptr)
        {
            if (!m_TweenObj->TweenEnded())
            {
            }
            else
            {
                vec3 bodyPos = m_pPhysicsBody->GetPosition();
                m_Position = bodyPos;
                m_Rotation = m_pPhysicsBody->GetRotation();
            }
        }
        else
        {
            vec3 bodyPos = m_pPhysicsBody->GetPosition();
            m_Position = bodyPos;
            m_Rotation = m_pPhysicsBody->GetRotation();
        }
    }

    m_ObjectMatrix.CreateSRT(m_Scale, m_Rotation, m_Position);

    if (m_TweenObj != nullptr)
    {
        if (!m_TweenObj->TweenEnded())
        {
            m_TweenObj->Update(deltaTime);
        }
    }

}

void GameObject::Draw(Camera* pCamera, std::vector<Light*> pLight)
{
    if (m_pMesh != 0)
    {
        m_pMesh->Draw(pCamera, this, m_pMaterial, pLight);
    }
}

void GameObject::OnEvent(fw::Event* pEvent)
{
    CollisionEvent* pcE = dynamic_cast<CollisionEvent*>(pEvent);
    if (pcE != nullptr)
    {
        GameObject* objA = static_cast<GameObject*>(pcE->GetDataA());
        GameObject* objB = static_cast<GameObject*>(pcE->GetDataB());

        if (pcE->GetCollisionType() == fw::CollisionType::Begin)
            OnHitFunction(objA, objB);

        if (pcE->GetCollisionType() == fw::CollisionType::End)
            OnCollisionEnd(objA, objB);
    }

    fw::RemoveObjectEvent* roEvent = dynamic_cast<fw::RemoveObjectEvent*>(pEvent);
    if (roEvent)
    {
        if (roEvent->GetRemoveObject() == this)
        {
            //Double check this object has an object pool even though it should have one by this point
            if (m_OwningPool != nullptr)
            {
                m_pScene->RemoveGameObject(this);
                m_OwningPool->ReturnObjectToPool(this);
            }
        }
    }

    //If input event then play tween
    if (fw::InputEvent* ie = dynamic_cast<fw::InputEvent*>(pEvent))
    {
    }

}

void GameObject::Activate()
{
    //TODO: Setup activate gameobject
    SetActive(true);
    if (m_pPhysicsBody)
    {
        m_pPhysicsBody->ActivateBody();
    }
}

void GameObject::Deactivate()
{
    //TODO: Setup deactivate gameobject
    SetActive(false);
    
    if (m_pPhysicsBody)
    {
        m_pPhysicsBody->DeactivateBody();
    }
}

void GameObject::OnHitFunction(GameObject* objA, GameObject* objB)
{

}

void GameObject::OnCollisionEnd(GameObject* objA, GameObject* objB)
{
}

void GameObject::Reset()
{
    m_Position = m_InitialPosition;
    m_Rotation = m_InitialRotation;
    m_Scale = m_InitialScale;

    if (m_pPhysicsBody != nullptr)
        m_pPhysicsBody->SetPosition(m_Position);

    m_ObjectMatrix.CreateSRT(m_InitialScale, m_InitialRotation, m_InitialPosition);

    if (m_OwningPool != nullptr)
    {
        m_pScene->GetGame()->GetFramework()->GetEventManager()->AddEventToQueue(new fw::RemoveObjectEvent(this));
    }
}

void GameObject::CreatePhysicsBody(bool isDynamic)
{
	m_pPhysicsBody = m_pScene->GetPhysicsWorld()->CreateBody(m_Position, 0, isDynamic, this);
}

void GameObject::CreateKinematicPhysicsBody()
{
    m_pPhysicsBody = m_pScene->GetPhysicsWorld()->CreateKinematicBody(m_Position, 0, this);
}

void GameObject::ApplyForce(vec3 dir, float force, vec3 origin)
{
    if (m_pPhysicsBody)
    {
        m_pPhysicsBody->AddForce(dir * force, origin, true);
    }
}

void GameObject::MakePhysicsBox(vec3 size)
{
    assert(m_pPhysicsBody); //Gotta make sure you have a body before you make a box
    if (m_pPhysicsBody)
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
