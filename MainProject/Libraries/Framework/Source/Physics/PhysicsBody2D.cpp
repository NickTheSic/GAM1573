#include "FrameworkPCH.h"
#include "PhysicsBody2D.h"
#include "box2d/box2d.h"

namespace fw
{
    PhysicsBody2D::PhysicsBody2D(b2Body* body) 
        : m_pBody(body)
    {
        
    }

    PhysicsBody2D::~PhysicsBody2D()
    {
        m_pBody->GetWorld()->DestroyBody(m_pBody);
    }

    void PhysicsBody2D::Update(float delta)
    {
       
    }

    Vector3 PhysicsBody2D::GetPosition()
    {
        return Vector3(m_pBody->GetPosition().x, m_pBody->GetPosition().y, 0);
    }

	Vector3 PhysicsBody2D::GetRotation()
	{
        float z = m_pBody->GetAngle();
		return Vector3(0,0, -z / PI * 180.0f);
	}

    void PhysicsBody2D::SetTransform(Vector3 pos, Vector3 rot)
    {
        b2Vec2 pos2 = b2Vec2(pos.x, pos.y);
        m_pBody->SetTransform(pos2, -rot.z / 180.0f * PI);
    }

    void PhysicsBody2D::SetBox(Vector3 size, bool bisSensor)
    {
		b2PolygonShape boxShape;
		boxShape.SetAsBox(size.x/2, size.y/2);

		b2FixtureDef fixtureDef;
		fixtureDef.shape = &boxShape;
		fixtureDef.density = 1;
		fixtureDef.isSensor = bisSensor;
		fixtureDef.friction = 0.2f;
		fixtureDef.restitution = 0.0f;

		m_pBody->CreateFixture(&fixtureDef);
    }

    void PhysicsBody2D::CreateBox(Vector3 size, bool bisSensor)
    {
        b2PolygonShape boxShape;
        boxShape.SetAsBox(size.x / 2, size.y / 2);

        b2FixtureDef fixtureDef;
        fixtureDef.shape = &boxShape;
        fixtureDef.density = 1;
        fixtureDef.isSensor = bisSensor;
        fixtureDef.friction = 0.2f;
        fixtureDef.restitution = 0.0f;

        m_pBody->CreateFixture(&fixtureDef);
    }

    void PhysicsBody2D::CreateCircle(float radius, bool isSensor)
    {
        b2CircleShape circleShape;
        circleShape.m_p.Set(0.0f, 0.0f);
        circleShape.m_radius = radius;

        b2FixtureDef fixtureDef;
        fixtureDef.shape = &circleShape;
        fixtureDef.density = 1;
        fixtureDef.isSensor = isSensor;
        fixtureDef.friction = 0.2f;
        fixtureDef.restitution = 0.0f;

        m_pBody->CreateFixture(&fixtureDef);
    }

    void PhysicsBody2D::SetCollisionFilter(unsigned short mask, unsigned short category)
    {
        b2Fixture* def = m_pBody->GetFixtureList();
        b2Filter filter;
        filter.maskBits = mask;
        filter.categoryBits = category;
        def->SetFilterData(filter);
    }

	void PhysicsBody2D::AddBox(Vector3 size, float density)
	{
	}

	void PhysicsBody2D::AddCircle(float radius, float density)
	{
	}

    void PhysicsBody2D::AddForce(Vector3 dir, Vector3 origin, bool wake)
    {
        b2Vec2 force = b2Vec2(dir.x, dir.y);
        b2Vec2 point = b2Vec2(origin.x, origin.y);
        m_pBody->ApplyForce(force, point, true);
    }

    void PhysicsBody2D::ApplyLinearImpulseToCenter(Vector3 impulse)
    {
        m_pBody->ApplyLinearImpulseToCenter(b2Vec2(impulse.x, impulse.y), true);
    }

    void PhysicsBody2D::ApplyTorque(Vector3 torque)
    {
        m_pBody->ApplyTorque(-torque.z, true);
    }

	void PhysicsBody2D::ActivateBody()
	{
        m_pBody->SetActive(true);
	}

	void PhysicsBody2D::DeactivateBody()
	{
        m_pBody->SetActive(false);
        m_pBody->SetAngularVelocity(0);
        m_pBody->SetLinearVelocity(b2Vec2(0, 0));
	}

}