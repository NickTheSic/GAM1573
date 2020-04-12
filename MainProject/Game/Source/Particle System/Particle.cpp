#include "GamePCH.h"
#include "Particle.h"

mat4 Particle::GetMartix()
{
	mat4 m;
	m.CreateSRT(m_Size, 0, m_Pos);
	return m;
}
