#pragma once
#include "Event.h"

namespace fw
{

	class RemoveObjectEvent : public Event
	{
		void* m_ObjToRemove;
	public:
		RemoveObjectEvent(void* objToRemove)
		{
			m_ObjToRemove = objToRemove;
		}
		~RemoveObjectEvent()
		{
			m_ObjToRemove = nullptr;
		}

		std::string GetType() override
		{
			return "RemoveObjectEvent";
		}

		const void* GetRemoveObject()
		{
			return m_ObjToRemove;
		}

	};

}