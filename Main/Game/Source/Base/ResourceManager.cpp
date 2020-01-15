#include "GamePCH.h"
#include "ResourceManager.h"
#include "Mesh.h"

#define MapDelete(map); for (auto p : map){delete p.second;}

ResourceManager::ResourceManager()
{

}

ResourceManager::~ResourceManager()
{
    MapDelete(m_Textures);
    MapDelete(m_Meshes);
    MapDelete(m_Shaders);
}

void ResourceManager::AddShader(std::string Name, fw::ShaderProgram* shader)
{
    m_Shaders[Name] = shader;
}

void ResourceManager::AddMesh(std::string Name, Mesh* mesh)
{
    m_Meshes[Name] = mesh;
}

void ResourceManager::AddTexture(std::string Name, fw::Texture* texture)
{
    m_Textures[Name] = texture;
}
