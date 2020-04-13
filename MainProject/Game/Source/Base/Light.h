#pragma once

struct Light
{
	vec3 Color;
	vec3 LightPosition;
	float Radius = 50;
	bool bIsActive = true;

	Light();
	Light(vec3 col, vec3 pos);
	~Light();
};