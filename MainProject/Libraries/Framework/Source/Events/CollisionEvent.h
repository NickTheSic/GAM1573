#pragma once
#include "Event.h"

namespace fw
{
	class CollisionEvent :
		public Event
	{
    protected:
        void* m_UserDataA = nullptr;
        void* m_UserDataB = nullptr;

	public:
        CollisionEvent(void* userDataA, void* userDataB)
        {
            m_UserDataA = userDataA;
            m_UserDataB = userDataB;
        }

        std::string GetType() override
        {
            return "CollisionEvent";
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
