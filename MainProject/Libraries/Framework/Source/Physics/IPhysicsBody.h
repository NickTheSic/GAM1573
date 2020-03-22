#pragma once

namespace fw
{
    class IPhysicsBody
    {
    public:
        virtual void Update(float delta) = 0;

        virtual Vector3 GetPosition() = 0;
        virtual Vector3 GetRotation() = 0;

        virtual void SetPosition(Vector3 pos) = 0;
        virtual void SetTransform(Vector3 pos, Vector3 rot = (0.0f,0.0f,0.0f)) = 0;
        virtual void SetBox(Vector3 size, bool bisSensor = false) = 0;

        virtual void CreateBox(Vector3 size, bool bIsSenor) = 0;
        virtual void CreateCircle(float radius, bool isSensor) = 0;

        virtual void AddBox(Vector3 size, float density) = 0;
        virtual void AddCircle(float radius, float density) = 0;

        virtual void AddForce(Vector3 dir, Vector3 origin, bool) = 0;
        virtual void ApplyLinearImpulseToCenter(Vector3 impulse) = 0;
        virtual void ApplyTorque(Vector3 torque) = 0;

        virtual void SetCollisionFilter(unsigned short mask, unsigned short category) = 0;

        virtual void ActivateBody() = 0;
        virtual void DeactivateBody() = 0;
    };
}