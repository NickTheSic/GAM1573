#pragma once
#include "IPhysicsWorld.h"

class b2World;

namespace fw
{
    class IPhysicsBody;

    class PhysicsWorld2D : public IPhysicsWorld
    {
    public:
        PhysicsWorld2D();
        virtual ~PhysicsWorld2D();

        virtual void Update(float delta) override;
        IPhysicsBody* CreateBody(Vector3 pos, float angle, bool isDynamic, void* pUserData) override;

    protected:
        b2World* m_pWorld;

        class Box2DContactListener* m_ContactListener;

        float m_TimeStep;
        int m_VelocityIterations;
        int m_PositionIterations;
    };

}

