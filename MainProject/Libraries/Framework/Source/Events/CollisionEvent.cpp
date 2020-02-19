#include "FrameworkPCH.h"
#include "CollisionEvent.h"

fw::CollisionEvent::CollisionEvent(void* userDataA, void* userDataB)
{
	
}

std::string fw::CollisionEvent::GetType()
{
	return "CollisionEvent";
}
