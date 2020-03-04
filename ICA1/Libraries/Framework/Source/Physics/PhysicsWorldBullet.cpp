#include "FrameworkPCH.h"

#undef new

#include "PhysicsWorldBullet.h"
#include "btBulletDynamicsCommon.h"

namespace fw
{

    PhysicsWorldBullet::PhysicsWorldBullet(Framework* pFramework)
    : PhysicsWorld( pFramework )
    {
        ///collision configuration contains default setup for memory, collision setup. Advanced users can create their own configuration.
        btDefaultCollisionConfiguration* m_pcollisionConfiguration = new btDefaultCollisionConfiguration();

        ///use the default collision dispatcher. For parallel processing you can use a diffent dispatcher (see Extras/BulletMultiThreaded)
        btCollisionDispatcher* m_pdispatcher = new btCollisionDispatcher(m_pcollisionConfiguration);

        ///btDbvtBroadphase is a good general purpose broadphase. You can also try out btAxis3Sweep.
        btBroadphaseInterface* m_poverlappingPairCache = new btDbvtBroadphase();

        ///the default constraint solver. For parallel processing you can use a different solver (see Extras/BulletMultiThreaded)
        btSequentialImpulseConstraintSolver* m_psolver = new btSequentialImpulseConstraintSolver;

        btDiscreteDynamicsWorld* m_pdynamicsWorld = new btDiscreteDynamicsWorld(m_pdispatcher, m_poverlappingPairCache, m_psolver, m_pcollisionConfiguration);

        m_pdynamicsWorld->setGravity(btVector3(0, -10, 0));
    }

    PhysicsWorldBullet::~PhysicsWorldBullet()
    {

        delete (m_pcollisionConfiguration);
        delete (m_pdispatcher);
        delete (m_poverlappingPairCache);
        delete (m_psolver);
        delete (m_pdynamicsWorld);
    }

    void PhysicsWorldBullet::Update(float deltaTime)
    {

    }

    PhysicsBody* PhysicsWorldBullet::CreateBody(Vector3 pos, Vector3 rot, bool isDynamic, void* pUserData)
    {
        return nullptr;
    }
}
