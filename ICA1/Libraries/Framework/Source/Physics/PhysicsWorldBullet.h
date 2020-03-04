#pragma once

#include "PhysicsWorld.h"

namespace fw
{
    class PhysicsBody;

    class PhysicsWorldBullet : public PhysicsWorld
    {
    protected:

    public:
        PhysicsWorldBullet(Framework* pFramework);
        virtual ~PhysicsWorldBullet();

        virtual void Update(float deltaTime) override;
        virtual PhysicsBody* CreateBody(Vector3 pos, Vector3 rot, bool isDynamic, void* pUserData) override;
    };
}
