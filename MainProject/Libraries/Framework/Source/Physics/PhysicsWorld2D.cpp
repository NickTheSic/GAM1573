#include "FrameworkPCH.h"
#include "PhysicsWorld2D.h"
#include "box2d/box2d.h"

namespace fw
{
    PhysicsWorld2D::PhysicsWorld2D()
    {
        m_pWorld = new b2World(b2Vec2(0, -10));

        m_TimeStep = 1.f / 60.0f;
        m_VelocityIterations = 8;
        m_PositionIterations = 3;
    }

    PhysicsWorld2D::~PhysicsWorld2D()
    {
        delete m_pWorld;
    }

    void PhysicsWorld2D::Update(float delta)
    {
        m_pWorld->Step(m_TimeStep, m_VelocityIterations, m_PositionIterations);
    }

    IPhysicsBody* PhysicsWorld2D::CreateBody(Vector3 pos, float angle, bool isDynamic, void* pUserData)
    {
        b2BodyDef bodydef;
        bodydef.position = b2Vec2(pos.x, pos.y); 
        bodydef.angle = angle; 
        bodydef.type = isDynamic ? b2_dynamicBody : b2_staticBody; 
        bodydef.userData = this; 
        b2Body* pBody = m_pWorld->CreateBody(&bodydef);
        PhysicsBody2D* pPhysicsBody = new PhysicsBody2D(pBody);

        return pPhysicsBody;
    }
}