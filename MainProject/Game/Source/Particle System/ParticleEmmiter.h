#pragma once

class Particle;
class ParticleRenderer;

class Camera;
struct Light;

class Material;

class ParticleEmmiter
{
protected:

    ParticleRenderer* m_pRenderer;

    std::vector<Particle*> m_InactiveParticles;
    std::vector<Particle*> m_ActiveParticles;

public:
    ParticleEmmiter(ParticleRenderer* pRend);
    ~ParticleEmmiter();

    void Emit(int num);
    void Update(float delta);

    void Draw(Camera* pCamera, Light* light = nullptr);

    Material* material;

};


