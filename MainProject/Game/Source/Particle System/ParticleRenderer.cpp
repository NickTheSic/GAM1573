#include "GamePCH.h"

#include "ParticleRenderer.h"
#include "Particle.h"
#include "Base/drawtransform.h"

ParticleRenderer::ParticleRenderer(int maxParticles)
    : Mesh()
{
    unsigned int size = maxParticles * 6;
    unsigned int* indices = new unsigned int[size];

    for (int i = 0; i < maxParticles; i++)
    {
        indices[i * 6 + 0] = i * 4 + 0;
        indices[i * 6 + 1] = i * 4 + 1;
        indices[i * 6 + 2] = i * 4 + 2;
        indices[i * 6 + 3] = i * 4 + 0;
        indices[i * 6 + 4] = i * 4 + 2;
        indices[i * 6 + 5] = i * 4 + 3;
    }

    glGenBuffers(1, &m_IBO);
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, m_IBO);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(GLuint) * size, indices, GL_STREAM_DRAW);

    delete[] indices;
}
    
ParticleRenderer::~ParticleRenderer()
{
   
}

void ParticleRenderer::AddParticle(Particle* p)
{
    vec3 pos = p->m_Pos;
    float size = p->m_Size / 2;

    vec3 bl = pos = vec3(-size, -size, 0);
    vec3 tl = pos = vec3(-size, size, 0);
    vec3 tr = pos = vec3(size, size, 0);
    vec3 br = pos = vec3(size, -size, 0);

    ColorByte color = p->m_Color;

    m_Vertices.push_back(VertexFormat(bl, color, vec2(0, 0), vec3(0, 0, -1)));
    m_Vertices.push_back(VertexFormat(tl, color, vec2(0, 1), vec3(0, 0, -1)));
    m_Vertices.push_back(VertexFormat(tr, color, vec2(1, 1), vec3(0, 0, -1)));
    m_Vertices.push_back(VertexFormat(br, color, vec2(1, 0), vec3(0, 0, -1)));


}

void ParticleRenderer::ClearRenderer()
{
    m_Vertices.clear();
}

void ParticleRenderer::Draw(Camera* pCamera, drawtransform* pDrawObject, Material* pMaterial, std::vector<Light*> light)
{
    if (m_Vertices.size() == 0) return;

    Mesh::Init(&m_Vertices[0], m_Vertices.size(), nullptr, 0, GL_TRIANGLES, GL_STREAM_DRAW);

    m_NumIndices = m_Vertices.size() / 4 * 6;

    //Set up some gl stuff
    glDepthMask(GL_FALSE);
    glBlendFunc(GL_ONE, GL_ONE);

    //Creating and deleting is innefficient but it is easy and I'm lazy
    drawtransform* dt = new drawtransform;
    Mesh::Draw(pCamera, dt, pMaterial, light);
    delete dt;

    //Reset that GL Stuff
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    glDepthMask(GL_TRUE);
}

