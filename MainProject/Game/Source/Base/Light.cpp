#include "GamePCH.h"
#include "Light.h"

Light::Light()
{
	Color = vec3(1);
	LightPosition = vec3(0);
	float Radius = 50;
}

Light::Light(vec3 col, vec3 pos)
{
	Color = col;
	LightPosition = pos;
	float Radius = 50;
}

Light::~Light()
{
}
