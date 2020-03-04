#include "FrameworkPCH.h"

#include "PhysicsBodyBullet.h"

//namespace fw
//{
//    PhysicsBodyBullet::PhysicsBodyBullet(b2Body* pBody)
//    {
//        m_pBody = pBody;
//    }
//
//    PhysicsBodyBullet::~PhysicsBodyBullet()
//    {
//        m_pBody->GetWorld()->DestroyBody( m_pBody );
//    }
//
//    void PhysicsBodyBullet::AddBox(Vector3 size, float density)
//    {
//        b2PolygonShape shape;
//        shape.SetAsBox( size.x/2, size.y/2 );
//
//        b2FixtureDef fixturedef;
//        fixturedef.shape = &shape;
//        fixturedef.density = density;
//        fixturedef.isSensor = false;
//        fixturedef.friction = 0.2f;
//        fixturedef.restitution = 0;
//
//        m_pBody->CreateFixture( &fixturedef );
//    }
//
//    void PhysicsBodyBullet::AddCircle(float radius, float density)
//    {
//        b2CircleShape shape;
//        shape.m_radius = radius;
//        shape.m_p.SetZero();
//
//        b2FixtureDef fixturedef;
//        fixturedef.shape = &shape;
//        fixturedef.density = density;
//        fixturedef.isSensor = false;
//        fixturedef.friction = 0.2f;
//        fixturedef.restitution = 0;
//
//        m_pBody->CreateFixture( &fixturedef );
//    }
//
//    Vector3 PhysicsBodyBullet::GetPosition()
//    {
//        b2Vec2 pos = m_pBody->GetPosition();
//        return Vector3( pos.x, pos.y, 0 );
//    }
//
//    Vector3 PhysicsBodyBullet::GetRotation()
//    {
//        float rot = m_pBody->GetAngle();
//        return Vector3( 0, 0, -rot / PI * 180.0f );
//    }
//
//    float PhysicsBodyBullet::GetMass()
//    {
//        return m_pBody->GetMass();
//    }
//
//    void PhysicsBodyBullet::SetTransform(Vector3 pos, Vector3 rot)
//    {
//        m_pBody->SetTransform( b2Vec2( pos.x, pos.y ), -rot.z / 180.0f * PI );
//    }
//
//    void PhysicsBodyBullet::SetLinearVelocity(Vector3 vel)
//    {
//        m_pBody->SetLinearVelocity( b2Vec2( vel.x, vel.y ) );
//    }
//
//    void PhysicsBodyBullet::SetAngularVelocity(Vector3 vel)
//    {
//        m_pBody->SetAngularVelocity( vel.z );
//    }
//
//    void PhysicsBodyBullet::SetAwake(bool awake)
//    {
//        m_pBody->SetAwake( awake );
//    }
//
//    void PhysicsBodyBullet::SetActive(bool active)
//    {
//        m_pBody->SetActive( active );
//    }
//
//    void PhysicsBodyBullet::ApplyLinearForceToCenter(Vector3 impulse)
//    {
//        m_pBody->ApplyForceToCenter( b2Vec2( impulse.x, impulse.y ), true );
//    }
//
//    void PhysicsBodyBullet::ApplyLinearImpulseToCenter(Vector3 impulse)
//    {
//        m_pBody->ApplyLinearImpulseToCenter( b2Vec2( impulse.x, impulse.y ), true );
//    }
//
//    void PhysicsBodyBullet::ApplyTorque(Vector3 torque)
//    {
//        m_pBody->ApplyTorque( -torque.z, true );
//    }
//}
