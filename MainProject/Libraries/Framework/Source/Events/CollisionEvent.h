#pragma once
#include "Event.h"

namespace fw
{

    enum class CollisionType
    {
        Begin,
        End,
    };

	class CollisionEvent :
		public Event
	{
    protected:
        void* m_UserDataA = nullptr;
        void* m_UserDataB = nullptr;
        CollisionType m_Type;

	public:
        CollisionEvent(void* userDataA, void* userDataB, CollisionType t)
        {
            m_UserDataA = userDataA;
            m_UserDataB = userDataB;
            m_Type = t;
        }

        std::string GetType() override
        {
            return "CollisionEvent";
        };

        CollisionType GetCollisionType()
        {
            return m_Type;
        };

        void* GetDataA()
        {
            return m_UserDataA;
        }

        void* GetDataB()
        {
            return m_UserDataB;
        }

	};
}
