#include "FrameworkPCH.h"
#include "PhysicsBody2D.h"
#include "box2d/box2d.h"

namespace fw
{
    PhysicsBody2D::PhysicsBody2D(b2Body* body) 
        : m_pBody(body)
    {

    }

    PhysicsBody2D::~PhysicsBody2D()
    {
        m_pBody->GetWorld()->DestroyBody(m_pBody);
    }

    void PhysicsBody2D::Update(float delta)
    {
       
    }

    Vector3 PhysicsBody2D::GetPosition()
    {
        return Vector3(m_pBody->GetPosition().x, m_pBody->GetPosition().y, 0);
    }

    void PhysicsBody2D::SetPosition(Vector3 pos)
    {
        b2Vec2 pos2 = b2Vec2(pos.x, pos.y);
        m_pBody->SetTransform(pos2, m_Angle);
    }

    void PhysicsBody2D::SetBox(Vector3 size)
    {
        b2EdgeShape edge;
        edge.Set(b2Vec2(-1, -1), b2Vec2(1, -1));

        b2FixtureDef fix;
        fix.shape = &edge;

        m_pBody->CreateFixture(&fix);
    }
}