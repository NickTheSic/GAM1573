#pragma once
#include "Event.h"

namespace fw
{
	class CollisionEvent :
		public Event
	{
    protected:
        void* m_UserDataA;
        void* m_USerDataB;

	public:
        CollisionEvent(void* userDataA, void* userDataB)
        {

        }

        std::string GetType() override
        {
            return "CollisionEvent";
        };

	};
}
