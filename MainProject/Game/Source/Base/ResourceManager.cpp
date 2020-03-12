#include "GamePCH.h"
#include "ResourceManager.h"
#include "Mesh.h"
#include "Material.h"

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
	ClearMaterials();
    ClearSounds();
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

void ResourceManager::ClearMaterials()
{
	MapDelete(m_Materials);
}

void ResourceManager::ClearSounds()
{
    MapDelete(m_Sounds);
}

void ResourceManager::AddMaterial(std::string Name, Material* material)
{
	m_Materials[Name] = material;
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

void ResourceManager::AddSound(std::string Name, fw::SoundObject* sound)
{
    m_Sounds[Name] = sound;
}
