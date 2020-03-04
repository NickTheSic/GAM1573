#include "FrameworkPCH.h"

#include "PhysicsWorldBullet.h"

namespace fw
{

    PhysicsWorldBullet::PhysicsWorldBullet(Framework* pFramework)
    : PhysicsWorld( pFramework )
    {

    }

    PhysicsWorldBullet::~PhysicsWorldBullet()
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
