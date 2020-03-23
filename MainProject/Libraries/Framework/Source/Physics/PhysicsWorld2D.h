#pragma once
#include "IPhysicsWorld.h"

class b2World;

namespace fw
{
    class IPhysicsBody;
    class Framework;

    class PhysicsWorld2D : public IPhysicsWorld
    {
    public:
        PhysicsWorld2D(ShaderProgram* shader, Framework* pFramework);
        virtual ~PhysicsWorld2D();

        virtual void Update(float delta) override;
        IPhysicsBody* CreateBody(Vector3 pos, float angle, bool isDynamic, void* pUserData) override;
        IPhysicsBody* CreateKinematicBody(Vector3 pos, float angle, void* pUserData) override;

        void SetDoesDebug(bool debug) { bDebug = debug; }

        virtual void DrawDebugData( MyMatrix* view, MyMatrix* proj);
        
        void CreateRevoluteJoint(IPhysicsBody* bodyA, IPhysicsBody* bodyB, Vector3 Anchor) override;
        void CreateRevoluteMotorJoint(IPhysicsBody* bodyA, IPhysicsBody* bodyB, Vector3 Anchor, float motorSpeed = 2) override;

		void CreatePrismaticJoint(IPhysicsBody* bodyA, IPhysicsBody* bodyB, Vector3 Anchor, Vector3 axis);
		void CreateWeldJoint(IPhysicsBody* bodyA, IPhysicsBody* bodyB, Vector3 Anchor);

        void RaycastLineAll(Vector3 begin, Vector3 end) override;

    protected:

        b2World* m_pWorld;

        class Box2DContactListener* m_ContactListener;
        class Box2DDebugDraw* m_pDebugDraw;

        ShaderProgram* m_pShader;

        float m_TimeStep;
        int m_VelocityIterations;
        int m_PositionIterations;

        bool bDebug;
    };
}

