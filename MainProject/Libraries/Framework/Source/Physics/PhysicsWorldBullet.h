#pragma once

#include "IPhysicsWorld.h"

class btDefaultCollisionConfiguration;
class btCollisionDispatcher;
class btBroadphaseInterface;
class btSequentialImpulseConstraintSolver;
class btDiscreteDynamicsWorld;

namespace fw
{
    class PhysicsBody;

    class PhysicsWorldBullet : public IPhysicsWorld
    {
    protected:

        btDefaultCollisionConfiguration* m_pcollisionConfiguration;
        btCollisionDispatcher* m_pdispatcher;
        btBroadphaseInterface* m_poverlappingPairCache;
        btSequentialImpulseConstraintSolver* m_psolver;
        btDiscreteDynamicsWorld* m_pdynamicsWorld;

    public:
        PhysicsWorldBullet(ShaderProgram* pShader, Framework* pFramework);
        virtual ~PhysicsWorldBullet();

        virtual void Update(float deltaTime) override;
        //virtual PhysicsBody* CreateBody(Vector3 pos, Vector3 rot, bool isDynamic, void* pUserData) override;
    };
}
