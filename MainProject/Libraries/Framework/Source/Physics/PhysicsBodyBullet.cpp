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
        delete m_pBody->getCollisionShape();
        m_pWorld->removeRigidBody(m_pBody);
        if (m_pBody != nullptr)
            delete m_pBody;
    }

   // void PhysicsBodyBullet::CreateBox(Vector3 size, bool isSensor)
   // {
   //     float density = 1;
   //
   //     btCollisionShape* Shape = new btBoxShape(btVector3(size.x*0.5, size.y * 0.5, size.z * 0.5));
   //     m_pBody->setCollisionShape(Shape);
   //     
   //     btVector3 localInertia(0, 0, 0);
   //     Shape->calculateLocalInertia(density, localInertia);
   //     m_pWorld->removeRigidBody(m_pBody);
   //     m_pBody->setMassProps(density, localInertia);
   //     m_pWorld->addRigidBody(m_pBody);
   // }

    void PhysicsBodyBullet::AddBox(Vector3 size, float density)
    {
        btCollisionShape* Shape = new btBoxShape(btVector3(size.x*0.5f, size.y * 0.5f, size.z * 0.5f));
        m_pBody->setCollisionShape(Shape);
   
        btVector3 localInertia(0, 0, 0);
        Shape->calculateLocalInertia(density, localInertia);
        m_pWorld->removeRigidBody(m_pBody);
        m_pBody->setMassProps(density, localInertia);
        m_pWorld->addRigidBody(m_pBody);
    }
   
    void PhysicsBodyBullet::AddCircle(float radius, float density)
    {
   
    }

    void PhysicsBodyBullet::SetCollisionFilter(unsigned short mask, unsigned short category)
    {

    }

    Vector3 PhysicsBodyBullet::GetPosition()
    {
        btVector3& pos = m_pBody->getWorldTransform().getOrigin();

        return Vector3( pos.getX(), pos.getY(), pos.getZ() );
    }

    Vector3 PhysicsBodyBullet::GetRotation()
    {
        float rot = 0;// m_pBody->GetAngle();
        return Vector3( 0, 0, -rot / PI * 180.0f );
    }

   // float PhysicsBodyBullet::GetMass()
   // {
   //     return 0.0f;
   // }

    void PhysicsBodyBullet::SetTransform(Vector3 pos, Vector3 rot)
    {
    }

   // void PhysicsBodyBullet::SetLinearVelocity(Vector3 vel)
   // {
   // }
   //
   // void PhysicsBodyBullet::SetAngularVelocity(Vector3 vel)
   // {
   // }
   //
   // void PhysicsBodyBullet::SetAwake(bool awake)
   // {
   // }
   //
   // void PhysicsBodyBullet::SetActive(bool active)
   // {
   // }
   //
   // void PhysicsBodyBullet::ApplyLinearForceToCenter(Vector3 impulse)
   // {
   // }
   //
    void PhysicsBodyBullet::ApplyLinearImpulseToCenter(Vector3 impulse)
    {
    }
   
    void PhysicsBodyBullet::ApplyTorque(Vector3 torque)
    {
    }
}
