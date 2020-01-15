#include "GamePCH.h"
#include "ResourceManager.h"
#include "Mesh.h"

#define MapDelete(map); do { for (auto p : map){delete p.second; p.second = nullptr;} map.clear(); } while(false);

ResourceManager::ResourceManager()
{

}

ResourceManager::~ResourceManager()
{
    ClearAll();
}

void ResourceManager::ClearAll()
{
    ClearTextures();
    ClearMeshes();
    ClearShaders();
}

void ResourceManager::ClearShaders()
{
    MapDelete(m_Shaders);
}

void ResourceManager::ClearMeshes()
{
    MapDelete(m_Meshes);
}

void ResourceManager::ClearTextures()
{
    MapDelete(m_Textures);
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
