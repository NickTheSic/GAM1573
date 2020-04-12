#include "GamePCH.h"

#include "ParticleEmmiter.h"
#include "Particle.h"
#include "ParticleRenderer.h"

ParticleEmmiter::ParticleEmmiter(ParticleRenderer* Render)
{
    m_pRenderer = Render;
    for (int p = 0; p < MaxParticles; p++)
    {
        m_InactiveParticles.push_back(new Particle());
    }
}
    
ParticleEmmiter::~ParticleEmmiter()
{
    for (int i = 0; i < m_InactiveParticles.size(); i++)
    {
        delete m_InactiveParticles[i];
    }
    m_InactiveParticles.clear();
    for (int i = 0; i < m_ActiveParticles.size(); i++)
    {
        delete m_ActiveParticles[i];
    }
    m_ActiveParticles.clear();
}

void ParticleEmmiter::Emit(int num)
{
    for (int i = 0; i < num; i++)
    {
        if (m_InactiveParticles.size() == 0)
            return;

        Particle* p = m_InactiveParticles.back();
        m_InactiveParticles.pop_back();

        //Initialize value of particle

        m_ActiveParticles.push_back(p);
    }
}

void ParticleEmmiter::Update(float delta)
{
    for (int i = 0; i < m_ActiveParticles.size(); i++)
    {
        //TODO Update all the particles;
    }

    for (int i = 0; i < m_ActiveParticles.size(); i++)
    {
        //Add particle to the renderer;
        m_pRenderer->AddParticle( m_ActiveParticles[i]);
    }
}

void ParticleEmmiter::Draw(Camera* pCamera, Light* light)
{
   // for (int i = 0; i < m_ActiveParticles.size(); i++)
   //     m_pRenderer->Draw(pCamera, m_ActiveParticles[i], nullptr, light);

    //m_pRenderer->Draw(pCamera, &m_ActiveParticles, material, light);
}
