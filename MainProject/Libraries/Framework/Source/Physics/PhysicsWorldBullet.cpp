#include "FrameworkPCH.h"
#undef new

#include "PhysicsWorldBullet.h"
#include "PhysicsBodyBullet.h"
#include "btBulletDynamicsCommon.h"

namespace fw
{

    PhysicsWorldBullet::PhysicsWorldBullet(ShaderProgram* pShader, Framework* pFramework)
        //: IPhysicsWorld(pShader, pFramework )
        :IPhysicsWorld()
    {
        ///collision configuration contains default setup for memory, collision setup. Advanced users can create their own configuration.
        m_pcollisionConfiguration = new btDefaultCollisionConfiguration();

        ///use the default collision dispatcher. For parallel processing you can use a diffent dispatcher (see Extras/BulletMultiThreaded)
        m_pdispatcher = new btCollisionDispatcher(m_pcollisionConfiguration);

        ///btDbvtBroadphase is a good general purpose broadphase. You can also try out btAxis3Sweep.
        m_poverlappingPairCache = new btDbvtBroadphase();

        ///the default constraint solver. For parallel processing you can use a different solver (see Extras/BulletMultiThreaded)
        m_psolver = new btSequentialImpulseConstraintSolver();

        m_pdynamicsWorld = new btDiscreteDynamicsWorld(m_pdispatcher, m_poverlappingPairCache, m_psolver, m_pcollisionConfiguration);

        m_pdynamicsWorld->setGravity(btVector3(0, -10, 0));
    }

    PhysicsWorldBullet::~PhysicsWorldBullet()
    {
        delete (m_pdynamicsWorld);
        delete (m_psolver);
        delete (m_poverlappingPairCache);
        delete (m_pdispatcher);
        delete (m_pcollisionConfiguration);
    }

    void PhysicsWorldBullet::Update(float deltaTime)
    {
        m_pdynamicsWorld->stepSimulation(deltaTime, 10);
    }

    //PhysicsBody* PhysicsWorldBullet::CreateBody(Vector3 pos, Vector3 rot, bool isDynamic, void* pUserData)
    //{
    //
    //    btTransform Transform;
    //    Transform.setIdentity();
    //    Transform.setOrigin(btVector3(pos.x, pos.y, pos.z));
    //    rot = rot * 0.0174533;
    //    Transform.setRotation(btQuaternion(rot.y, rot.x, rot.z));
    //
    //    btScalar mass(0.);
    //
    //    //rigidbody is dynamic if and only if mass is non zero, otherwise static
    //    //bool isDynamic = (mass != 0.f);
    //
    //    //using motionstate is optional, it provides interpolation capabilities, and only synchronizes 'active' objects
    //    btDefaultMotionState* myMotionState = new btDefaultMotionState(Transform);
    //    btRigidBody::btRigidBodyConstructionInfo rbInfo(0.0f, myMotionState, nullptr);
    //    btRigidBody* body = new btRigidBody(rbInfo);
    //
    //    //add the body to the dynamics world
    //    m_pdynamicsWorld->addRigidBody(body);
    //
    //    PhysicsBody* pBody = new PhysicsBodyBullet(body, m_pdynamicsWorld);
    //
    //    return pBody;
    //}
}
