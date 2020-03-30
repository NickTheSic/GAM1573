#pragma once

class Light
{
public:
	vec3 Color;
	vec3 LightPosition;

public:
	Light(vec3 col, vec3 pos);
	~Light();

};

