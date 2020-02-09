#include "GamePCH.h"
#include "WaterPlane.h"

WaterPlane::WaterPlane(BaseScene* pScene, std::string name, vec3 pos, vec3 rot, vec3 scale, Mesh* pMesh, Material* pMaterial)
    :GameObject(pScene, name, pos, rot, scale, pMesh, pMaterial)
{

}

WaterPlane::~WaterPlane()
{

}

void WaterPlane::Update(float delta)
{

}

float WaterPlane::GetAmplitude()
{
    return m_Amplitude;
}
