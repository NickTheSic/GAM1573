#include "GamePCH.h"
#include "Light.h"

Light::Light(vec3 col, vec3 pos)
{
	Color = col;
	LightPosition = pos;
}

Light::~Light()
{
}
