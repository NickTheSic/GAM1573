#pragma once

#include "IPhysicsBody.h"

class btRigidBody;
class btDiscreteDynamicsWorld;

namespace fw
{
    class PhysicsBodyBullet : public IPhysicsBody
    {
    protected:
        btRigidBody* m_pBody;
        btDiscreteDynamicsWorld* m_pWorld;

    public:
        PhysicsBodyBullet(btRigidBody* pBody, btDiscreteDynamicsWorld* world);
        virtual ~PhysicsBodyBullet();

        void AddBox(Vector3 size, float density) override;
        //virtual void CreateBox(Vector3 size, bool isSensor) override;
        void AddCircle(float radius, float density) override;

        virtual Vector3 GetPosition() override;

        virtual Vector3 GetRotation() override;
        //virtual float GetMass() override;

        void SetCollisionFilter(unsigned short mask, unsigned short category) override;

        virtual void SetTransform(Vector3 pos, Vector3 rot) override;
        //virtual void SetLinearVelocity(Vector3 vel) override;
        //virtual void SetAngularVelocity(Vector3 vel) override;
        //virtual void SetAwake(bool awake) override;
        //virtual void SetActive(bool active) override;
        //
        //virtual void ApplyLinearForceToCenter(Vector3 impulse) override;
        virtual void ApplyLinearImpulseToCenter(Vector3 impulse) override;
        virtual void ApplyTorque(Vector3 torque) override;
    };
}
