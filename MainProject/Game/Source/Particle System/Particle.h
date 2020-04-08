#pragma once

class Particle
{
public:

	vec3 m_Pos;
	float m_Size;
	ColorByte m_Color;
	vec3 m_Velocity;

public:

	Particle() { Init(0,2,ColorByte(255,255,255,255),0); }
	virtual ~Particle() {}

	void Init(vec3 pos, float size, ColorByte col, vec3 vel)
	{
		m_Pos = pos;
		m_Size = size;
		m_Color = col;
		m_Velocity = vel;
	}

};

