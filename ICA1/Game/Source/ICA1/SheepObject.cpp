#include "GamePCH.h"

#include "SheepObject.h"
#include "SheepTitleCard.h"
#include "ICA1Scene.h"
#include "Scenes/BaseScene.h"
#include "GameObjects/PlayerController.h"
#include "MeteorObject.h"

SheepObject::SheepObject(BaseScene* pScene, std::string name, vec3 pos, vec3 rot, vec3 scale, Mesh* pMesh, fw::ShaderProgram* pShader, fw::Texture* pTexture)
: GameObject( pScene, name, pos, rot, scale, pMesh, pShader, pTexture )
{
    m_pController = nullptr;

    m_IsDead = false;
    m_CanJump = true;
}

SheepObject::~SheepObject()
{
}

void SheepObject::Reset()
{
    GameObject::Reset();

    m_IsDead = false;
    m_CanJump = true;
}

void SheepObject::SetController(PlayerController* pController)
{
    m_pController = pController;
}

void SheepObject::Update(float deltaTime)
{
    GameObject::Update( deltaTime );

    if( m_pController == 0 )
        return;

    if( m_IsDead == true )
    {
        m_pBody->SetTransform( vec3( 10000, 0, 0 ), 0 );
        ((ICA1Scene*)m_pScene)->GetLose()->Display();
        return;
    }

    if( m_Position.y < -5 )
    {
        ((ICA1Scene*)m_pScene)->GetWin()->Display();
    }

    // TODO_ICA1: Make the SheepObject make small jumps to the left or right based on input from the player controller object.



    if (m_CanJump)
    {
        float x = 0.5;
        float y = 3;
        if (m_pController->IsLeftHeld())
        {

            m_CanJump = false;
            m_pBody->ApplyLinearImpulseToCenter(vec3(-x, y, 0));
       }
        if (m_pController->IsRightHeld())
        {

            m_CanJump = false;
            m_pBody->ApplyLinearImpulseToCenter(vec3(x,y, 0));
        }
    }




}

void SheepObject::Die()
{
    // TODO_ICA1: Hide the sheep, disable input and call a scene method to spawn a bunch of meat chunks.

    m_IsDead = true;


    ICA1Scene* scene = dynamic_cast<ICA1Scene*>(m_pScene);
    if (scene)
    {
        scene->SpawnMeatChunks(this->GetPosition(), 10);
    }

}

void SheepObject::OnCollision(GameObject* pOtherGameObject, vec3 worldPosition, vec3 worldNormal)
{
    GameObject::OnCollision( pOtherGameObject, worldPosition, worldNormal );

    // TODO_ICA1: Based on the normal of the collision, allow the sheep to jump.
    //            Use only the normal to detect the ground.
    if (pOtherGameObject->GetName() == "Ground")
    {
        m_CanJump = true;
    }


    // TODO_ICA1: If hit by a meteor, call die().
    MeteorObject* mtr = dynamic_cast<MeteorObject*>(pOtherGameObject);
    if (mtr)
    {
        Die();
    }

}
