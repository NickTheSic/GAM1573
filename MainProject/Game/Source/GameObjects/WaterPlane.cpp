#include "GamePCH.h"
#include "WaterPlane.h"

WaterPlane::WaterPlane(BaseScene* pScene, std::string name, vec3 pos, vec3 rot, vec3 scale, Mesh* pMesh, Material* pMaterial, float amplitude)
    :GameObject(pScene, name, pos, rot, scale, pMesh, pMaterial)
{
    m_Amplitude = amplitude;
}

WaterPlane::~WaterPlane()
{

}

void WaterPlane::Update(float delta)
{
    GameObject::Update(delta);
    ImGui::Begin("Water plane settings");

    ImGui::DragFloat("Amplitude", &m_Amplitude, 0.2f);

    ImGui::End();
}

float WaterPlane::GetAmplitude()
{
    return m_Amplitude;
}
