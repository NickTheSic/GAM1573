#pragma once

#include "Base/Mesh.h"
#include "Base/VertexFormat.h"
class Particle;
class drawtransform;

class ParticleRenderer : public Mesh
{
protected:
    std::vector<VertexFormat> m_Vertices;

public:
    ParticleRenderer(int maxParticles);
    ~ParticleRenderer();

    void AddParticle(Particle* p);
    void ClearRenderer();

    virtual void Draw(Camera* pCamera, drawtransform* pDrawObject, Material* pMaterial, std::vector<Light*> light) override;
};


