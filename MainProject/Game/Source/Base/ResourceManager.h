#pragma once

#include <stdlib.h>

class fw::ShaderProgram;
class Mesh;
class fw::Texture;
class Material;
class fw::SoundObject;

class ResourceManager
{
protected:
    std::map<std::string, fw::ShaderProgram*> m_Shaders;
    std::map<std::string, Mesh*> m_Meshes;
    std::map<std::string, fw::Texture*> m_Textures;
	std::map<std::string, Material*> m_Materials;
    std::map<std::string, fw::SoundObject*> m_Sounds;

public:
    ResourceManager();
    ~ResourceManager();

    void ClearAll();
    void ClearShaders();
    void ClearMeshes();
    void ClearTextures();
	void ClearMaterials();
    void ClearSounds();

	void AddMaterial(std::string Name, Material* material);
	inline Material* GetMaterial(const std::string& key) { return m_Materials[key]; }

    void AddShader(std::string Name, fw::ShaderProgram* shader);
    inline fw::ShaderProgram* GetShader(const std::string& key) { return m_Shaders[key]; }

    void AddMesh(std::string Name, Mesh* mesh);
    inline Mesh* GetMesh(const std::string& key) { return m_Meshes[key]; }

    void AddTexture(std::string Name, fw::Texture* texture);
    inline fw::Texture* GetTexture(const std::string& key) {return m_Textures[key]; }

    void AddSound(std::string Name, fw::SoundObject* sound);
    inline fw::SoundObject* GetSound(const std::string& key) { return m_Sounds[key]; }

};

