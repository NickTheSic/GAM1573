#include "FrameworkPCH.h"
#undef new
#include "PhysicsBodyBullet.h"
#include "btBulletDynamicsCommon.h"

namespace fw
{
    PhysicsBodyBullet::PhysicsBodyBullet(btRigidBody* pBody, btDiscreteDynamicsWorld* world)
    {
        m_pWorld = world;
        m_pBody = pBody;
    }

    PhysicsBodyBullet::~PhysicsBodyBullet()
    {
        //m_pBody->DestroyBody( m_pBody );
        m_pWorld->removeRigidBody(m_pBody);
        if (m_pBody != nullptr)
            delete m_pBody;
    }

    void PhysicsBodyBullet::AddBox(Vector3 size, float density)
    {

    }

    void PhysicsBodyBullet::AddCircle(float radius, float density)
    {

    }

    Vector3 PhysicsBodyBullet::GetPosition()
    {
        //btVector3 pos = m_pBody->GetPosition();
        Vector3 pos = Vector3(0, 0, 0);
        return Vector3( pos.x, pos.y, pos.z );
    }

    Vector3 PhysicsBodyBullet::GetRotation()
    {
        float rot = 0;// m_pBody->GetAngle();
        return Vector3( 0, 0, -rot / PI * 180.0f );
    }

    float PhysicsBodyBullet::GetMass()
    {
        return 0.0f;
    }

    void PhysicsBodyBullet::SetTransform(Vector3 pos, Vector3 rot)
    {
    }

    void PhysicsBodyBullet::SetLinearVelocity(Vector3 vel)
    {
    }

    void PhysicsBodyBullet::SetAngularVelocity(Vector3 vel)
    {
    }

    void PhysicsBodyBullet::SetAwake(bool awake)
    {
    }

    void PhysicsBodyBullet::SetActive(bool active)
    {
    }

    void PhysicsBodyBullet::ApplyLinearForceToCenter(Vector3 impulse)
    {
    }

    void PhysicsBodyBullet::ApplyLinearImpulseToCenter(Vector3 impulse)
    {
    }

    void PhysicsBodyBullet::ApplyTorque(Vector3 torque)
    {
    }
}
