#pragma once
#include "Event.h"

namespace fw
{
	class CollisionEvent :
		public Event
	{
	public:
		CollisionEvent(void* userDataA, void* userDataB);

        std::string GetType() override
        {
            return "CollisionEvent";
        };

	};
}
