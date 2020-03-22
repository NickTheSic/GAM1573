#pragma once
#include "IPhysicsBody.h"

class b2Body;

namespace fw
{
    class PhysicsBody2D : public IPhysicsBody
    {
    public:
        PhysicsBody2D(b2Body* body);
        virtual ~PhysicsBody2D();

        void Update(float delta) override;

        Vector3 GetPosition() override;
        Vector3 GetRotation() override;
        void SetPosition(Vector3 pos) override { SetTransform(pos, Vector3(0, 0, 0)); };
        void SetTransform(Vector3 pos, Vector3 rot) override;

        void SetBox(Vector3 size, bool bisSensor = false) override;
        void CreateBox(Vector3 size, bool bisSensor) override;
        void CreateCircle(float radius, bool isSensor) override;

        void SetCollisionFilter(unsigned short mask, unsigned short category) override;

        void AddBox(Vector3 size, float density);
        void AddCircle(float radius, float density);

        void AddForce(Vector3 dir, Vector3 origin, bool wake = true) override;
        void ApplyLinearImpulseToCenter(Vector3 impulse);
        void ApplyTorque(Vector3 torque);

        b2Body* GetB2Body() { return m_pBody; };

        void ActivateBody() ;
        void DeactivateBody();

    protected:
        b2Body* m_pBody;
        //float m_Angle;
    };
}