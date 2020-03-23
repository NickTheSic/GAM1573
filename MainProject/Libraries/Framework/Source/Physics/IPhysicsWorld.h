#pragma once
#include "FrameworkPCH.h"
namespace fw
{
    class IPhysicsBody;
    class IPhysicsWorld
    {
    public:
        virtual ~IPhysicsWorld() {};
        virtual void Update(float delta) = 0;
        virtual IPhysicsBody* CreateBody(Vector3 pos, float angle, bool isDynamic, void* pUserData) = 0;
        virtual IPhysicsBody* CreateKinematicBody(Vector3 pos, float angle, void* pUserData) = 0;
        virtual void DrawDebugData(MyMatrix* view, MyMatrix* proj) = 0;

        virtual void RaycastLineAll(Vector3 begin, Vector3 end) = 0;
        
        virtual void CreateRevoluteJoint(IPhysicsBody* bodyA, IPhysicsBody* bodyB, Vector3 Anchor) = 0;
        virtual void CreateRevoluteMotorJoint(IPhysicsBody* bodyA, IPhysicsBody* bodyB, Vector3 Anchor, float motorSpeed = 2) = 0;

		virtual void CreatePrismaticJoint(IPhysicsBody* bodyA, IPhysicsBody* bodyB, Vector3 Anchor, Vector3 axis ) = 0;
		virtual void CreateWeldJoint(IPhysicsBody* bodyA, IPhysicsBody* bodyB, Vector3 Anchor) = 0;
    };
}