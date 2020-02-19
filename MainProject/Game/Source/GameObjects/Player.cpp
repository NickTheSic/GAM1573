#include "GamePCH.h"

#include "Game.h"
#include "Base/Mesh.h"
#include "Base/Material.h"
#include "GameObjects/GameObject.h"
#include "GameObjects/Player.h"
#include "GameObjects/PlayerController.h"
#include "Scenes/BaseScene.h"

using namespace fw;

Player::Player(BaseScene* pScene, Mesh* pMesh, Material* pMaterial, vec3 position, int playerNum, PlayerController* pController)
: GameObject( pScene, "Player", position, vec3(0,0,0), vec3(1,1,1), pMesh, pMaterial  )
, m_PlayerNumber( playerNum )
, m_pController( pController )
{

}
    
Player::~Player()
{
}

void Player::Update(float deltaTime)
{
    GameObject::Update( deltaTime );

    float speed = 30;
    vec2 dir( 0, 0 );

	if (m_pController)
	{
		if (m_pController->IsHeld(PlayerController::Up ))
			dir.y = 1;  
		if (m_pController->IsHeld(PlayerController::Down) )
			dir.y = -1;  
		if (m_pController->IsHeld(PlayerController::Left) )
			dir.x = -1;  
		if (m_pController->IsHeld(PlayerController::Right) )
			dir.x = 1;

        if (m_pController->WasPressed(PlayerController::Reset))
        {
            Reset();
        }
	}
    //m_Position += dir * speed * deltaTime;
    ApplyForce(dir, speed, GetPosition());
    if (m_pPhysicsBody)
    {
      // m_pPhysicsBody->SetPosition(m_Position);
    }

    if (m_pPhysicsBody != nullptr)
    {
        ImGui::Text("%f", m_pPhysicsBody->GetPosition().y);
    }
}

void Player::Reset()
{
    //Have to reset the fall speed on the body too somehow
    m_Position = vec3(0, 0, 0);
    m_pPhysicsBody->DeactivateBody();
    m_pPhysicsBody->ActivateBody();
    m_pPhysicsBody->SetPosition(vec3(0,0,0));
}
