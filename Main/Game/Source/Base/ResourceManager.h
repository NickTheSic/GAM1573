#pragma once

#include <stdlib.h>

class fw::ShaderProgram;
class Mesh;
class fw::Texture;

class ResourceManager
{
protected:
    std::map<std::string, fw::ShaderProgram*> m_Shaders;
    std::map<std::string, Mesh*> m_Meshes;
    std::map<std::string, fw::Texture*> m_Textures;

public:
    ResourceManager();
    ~ResourceManager();

    void ClearAll();
    void ClearShaders();
    void ClearMeshes();
    void ClearTextures();

    void AddShader(std::string Name, fw::ShaderProgram* shader);
    inline fw::ShaderProgram* GetShader(const std::string& key) { return m_Shaders[key]; }

    void AddMesh(std::string Name, Mesh* mesh);
    inline Mesh* GetMesh(const std::string& key) { return m_Meshes[key]; }

    void AddTexture(std::string Name, fw::Texture* texture);
    inline fw::Texture* GetTexture(const std::string& key) {return m_Textures[key]; }

};

