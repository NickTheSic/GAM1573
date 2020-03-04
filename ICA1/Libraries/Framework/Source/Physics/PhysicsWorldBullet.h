#pragma once

#include "PhysicsWorld.h"

class b2World;

namespace fw
{
    class PhysicsBody;
    class PhysicsBody2D;
    class Box2DContactListener;

    class PhysicsWorldBullet : public PhysicsWorld
    {
    protected:
        b2World* m_pWorld;
        Box2DContactListener* m_pContactListener;

    public:
        PhysicsWorldBullet(Framework* pFramework);
        virtual ~PhysicsWorldBullet();

        virtual void Update(float deltaTime) override;
        virtual PhysicsBody* CreateBody(Vector3 pos, Vector3 rot, bool isDynamic, void* pUserData) override;
    };
}
