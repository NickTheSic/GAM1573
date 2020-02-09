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
    //m_pPhysicsBody = m_pScene->GetGame()->GetPhysicsWorld()->CreateBody(position, 0, true, this);
    //SetPhysicsBody(m_pPhysicsBody);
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
		if (m_pController->m_Up)
			dir.y = 1;
		if (m_pController->m_Down)
			dir.y = -1;
		if (m_pController->m_Left)
			dir.x = -1;
		if (m_pController->m_Right)
			dir.x = 1;
	}
    //m_Position += dir * speed * deltaTime;
    ApplyForce(dir, speed, GetPosition());
    if (m_pPhysicsBody)
    {
        m_pPhysicsBody->SetPosition(m_Position);
    }

    if (m_pPhysicsBody != nullptr)
    {
        ImGui::Text("%f", m_pPhysicsBody->GetPosition().y);
    }
}
