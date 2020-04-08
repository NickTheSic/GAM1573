#pragma once

#include "Base/Mesh.h"
#include "Base/VertexFormat.h"
class Particle;

class ParticleRenderer : public Mesh
{
protected:
    std::vector<VertexFormat> m_Vertices;

public:
    ParticleRenderer(int maxParticles);
    ~ParticleRenderer();

    void AddParticle(Particle* p);
    void ClearRenderer();

    virtual void Draw(Camera* pCamera, void* pDrawObject, Material* pMaterial, Light* light = nullptr) override;
};


