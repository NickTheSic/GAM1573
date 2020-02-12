#pragma once
#include "GameObject.h"
class WaterPlane :
    public GameObject
{
public:
    WaterPlane(BaseScene* pScene, std::string name, vec3 pos, vec3 rot, vec3 scale, Mesh* pMesh, Material* pMaterial, float amplitude = 0.5f, float rippleTime = 5.0f);
    ~WaterPlane();

    void Update(float delta) override;

    float GetAmplitude();
    float GetRippleSpeed();

protected:
    float m_Amplitude;
    float m_RippleTime;
    vec3 m_RipplePositions;

};

