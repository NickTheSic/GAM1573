#include "FrameworkPCH.h"

#include "PhysicsWorldBullet.h"
//#include "box2d/box2d.h"

namespace fw
{

    PhysicsWorldBullet::PhysicsWorld2D(Framework* pFramework)
    : PhysicsWorld( pFramework )
    {

    }

    PhysicsWorldBullet::~PhysicsWorld2D()
    {

    }

    void PhysicsWorldBullet::Update(float deltaTime)
    {

    }

    PhysicsBody* PhysicsWorldBullet::CreateBody(Vector3 pos, Vector3 rot, bool isDynamic, void* pUserData)
    {
        return nullptr;
    }
}
