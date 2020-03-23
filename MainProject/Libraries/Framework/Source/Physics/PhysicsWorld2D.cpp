#include "FrameworkPCH.h"
#include "PhysicsWorld2D.h"
#include "box2d/box2d.h"
#include "Box2DDebugDraw.h"
#include "../Utility/ShaderProgram.h"


namespace fw
{

    class Box2DContactListener : public b2ContactListener
    {
    protected:
        Framework* m_pFramework;

    public:
        Box2DContactListener(Framework* pFramework):
            m_pFramework(pFramework)
        {

        };

        virtual void BeginContact(b2Contact* contact) override
        {
            /*TODO
               void* pUserDataA Get FixtureA->GEtBody->Getuser data
               void* userdataB GetFixtureB GetBody GetUSerData();

               Send event to the game

               CollisionEvent pEvent = new CollisionEvent( userDataA, user data b, world normal

               Framework-> Get event manager -> Add Event // NEed to add a framework
              */

            b2Fixture* fixA = contact->GetFixtureA();
            b2Fixture* fixB = contact->GetFixtureB();

            b2Filter filtA = fixA->GetFilterData();
            b2Filter filtB = fixB->GetFilterData();

            //This is collision filtering right?
            if ((filtA.maskBits & filtB.categoryBits) != 0
                && (filtB.maskBits & filtA.maskBits) != 0)
            {

                void* pUserDataA = fixA->GetBody()->GetUserData();
                void* pUserDataB = fixB->GetBody()->GetUserData();

                CollisionEvent* pCEvent = new CollisionEvent(pUserDataA, pUserDataB, fw::CollisionType::Begin);
                m_pFramework->GetEventManager()->AddEventToQueue(pCEvent);
            }
        }

        virtual void EndContact(b2Contact* contact) override
        {
            //Probably gotta send an event back TODO
            void* pUserDataA = contact->GetFixtureA()->GetBody()->GetUserData();
            void* pUserDataB = contact->GetFixtureB()->GetBody()->GetUserData();

            CollisionEvent* pCEvent = new CollisionEvent(pUserDataA, pUserDataB, fw::CollisionType::End);
            m_pFramework->GetEventManager()->AddEventToQueue(pCEvent);
        }
    };



    PhysicsWorld2D::PhysicsWorld2D(ShaderProgram* shader, Framework* pFramework)
    {
        m_pWorld = new b2World(b2Vec2(0, -10));

        m_TimeStep = 1.f / 60.0f;
        m_VelocityIterations = 8;
        m_PositionIterations = 3;

        m_ContactListener = new Box2DContactListener(pFramework);
        m_pWorld->SetContactListener(m_ContactListener);


        m_pDebugDraw = new Box2DDebugDraw(shader, nullptr, nullptr);

        uint32 flags = b2Draw::e_shapeBit;
        flags |= b2Draw::e_jointBit;
        //flags |= b2Draw::e_aabbBit;
        //flags |= b2Draw::e_pairBit;

        bDebug = true;

        m_pDebugDraw->SetFlags(flags);

        m_pWorld->SetDebugDraw(m_pDebugDraw);
    }

    PhysicsWorld2D::~PhysicsWorld2D()
    {
        delete m_pDebugDraw;
        delete m_ContactListener;
        delete m_pWorld;
    }

    void PhysicsWorld2D::Update(float delta)
    {
        m_pWorld->Step(m_TimeStep, m_VelocityIterations, m_PositionIterations);
    }

    IPhysicsBody* PhysicsWorld2D::CreateBody(Vector3 pos, float angle, bool isDynamic, void* pUserData)
    {
        b2BodyDef bodydef;
        bodydef.position = b2Vec2(pos.x, pos.y); 
        bodydef.angle = angle; 
        bodydef.type = isDynamic ? b2_dynamicBody : b2_staticBody; 
        bodydef.userData = pUserData; 
        b2Body* pBody = m_pWorld->CreateBody(&bodydef);
        PhysicsBody2D* pPhysicsBody = new PhysicsBody2D(pBody);

        return pPhysicsBody;
    }

    IPhysicsBody* PhysicsWorld2D::CreateKinematicBody(Vector3 pos, float angle, void* pUserData)
    {
        b2BodyDef bodydef;
        bodydef.position = b2Vec2(pos.x, pos.y);
        bodydef.angle = angle;
        bodydef.type = b2_kinematicBody;
        bodydef.userData = this;
        b2Body* pBody = m_pWorld->CreateBody(&bodydef);
        PhysicsBody2D* pPhysicsBody = new PhysicsBody2D(pBody);

        return pPhysicsBody;
    }

    void PhysicsWorld2D::DrawDebugData(MyMatrix* view, MyMatrix* proj)
    {
        if (bDebug)
        {
            m_pDebugDraw->SetViewProjMatrices(view, proj);
            m_pWorld->DrawDebugData();
        }
    }

    void PhysicsWorld2D::CreateRevoluteJoint(IPhysicsBody* bodyA, IPhysicsBody* bodyB, Vector3 Anchor)
    {
         b2RevoluteJointDef jointDef; 

        b2Body* Body2DA = dynamic_cast<PhysicsBody2D*>(bodyA)->GetB2Body() ;
        b2Body* Body2DB = dynamic_cast<PhysicsBody2D*>(bodyB)->GetB2Body() ;

        if (Body2DA && Body2DB)
        {
            b2Vec2 anchorPos(Anchor.x, Anchor.y);

            jointDef.collideConnected = false;

            jointDef.Initialize(Body2DA, Body2DB, anchorPos);

            m_pWorld->CreateJoint(&jointDef);
        }
    }

    void PhysicsWorld2D::CreateRevoluteMotorJoint(IPhysicsBody* bodyA, IPhysicsBody* bodyB, Vector3 Anchor, float motorSpeed)
    {
        b2RevoluteJointDef jointDef;

        b2Body* Body2DA = dynamic_cast<PhysicsBody2D*>(bodyA)->GetB2Body();
        b2Body* Body2DB = dynamic_cast<PhysicsBody2D*>(bodyB)->GetB2Body();

        if (Body2DA && Body2DB)
        {
            b2Vec2 anchorPos(Anchor.x, Anchor.y);

            jointDef.enableMotor = true;
            jointDef.motorSpeed = motorSpeed;
            jointDef.maxMotorTorque = motorSpeed;
            jointDef.enableLimit = false;
            jointDef.collideConnected = false;
            jointDef.bodyA = Body2DA;
            jointDef.bodyB = Body2DB;

            jointDef.Initialize(Body2DA, Body2DB, anchorPos);

            m_pWorld->CreateJoint(&jointDef);
        }
    }

	void PhysicsWorld2D::CreatePrismaticJoint(IPhysicsBody* bodyA, IPhysicsBody* bodyB, Vector3 Anchor, Vector3 axis)
	{
		b2PrismaticJointDef jointDef;

		b2Body* Body2DA = dynamic_cast<PhysicsBody2D*>(bodyA)->GetB2Body();
		b2Body* Body2DB = dynamic_cast<PhysicsBody2D*>(bodyB)->GetB2Body();

		if (Body2DA && Body2DB)
		{
			b2Vec2 anchorPos(Anchor.x, Anchor.y);
			b2Vec2 b2axis(axis.x, axis.y);

			jointDef.enableMotor = true;
			jointDef.motorSpeed = 0;
            jointDef.lowerTranslation = -10;
            jointDef.upperTranslation = 10;
			jointDef.enableLimit = true;
			jointDef.collideConnected = false;
			jointDef.bodyA = Body2DA;
			jointDef.bodyB = Body2DB;

			jointDef.Initialize(Body2DA, Body2DB, anchorPos, b2axis);

			m_pWorld->CreateJoint(&jointDef);
		}

	}

	void PhysicsWorld2D::CreateWeldJoint(IPhysicsBody* bodyA, IPhysicsBody* bodyB, Vector3 Anchor)
	{
		b2WeldJointDef jointDef;

		b2Body* Body2DA = dynamic_cast<PhysicsBody2D*>(bodyA)->GetB2Body();
		b2Body* Body2DB = dynamic_cast<PhysicsBody2D*>(bodyB)->GetB2Body();

		if (Body2DA && Body2DB)
		{
			b2Vec2 anchorPos(Anchor.x, Anchor.y);

			jointDef.collideConnected = false;
			jointDef.bodyA = Body2DA;
			jointDef.bodyB = Body2DB;

			jointDef.Initialize(Body2DA, Body2DB, anchorPos);

			m_pWorld->CreateJoint(&jointDef);
		}
	}

    void PhysicsWorld2D::RaycastLineAll(Vector3 begin, Vector3 end)
    {
        b2Vec2 point1(begin.x, begin.y);
        b2Vec2 point2(begin.x, begin.y);

        //m_pWorld->RayCast(&rcallback, point1, point2);
    }
}