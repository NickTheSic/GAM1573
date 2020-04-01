#pragma once

struct Light
{
	vec3 Color;
	vec3 LightPosition;

	Light();
	Light(vec3 col, vec3 pos);
	~Light();
};