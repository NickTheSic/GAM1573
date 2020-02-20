#pragma once

#include "VertexFormat.h"

//I wanted to add ASYNC stuff
struct MeshInitData
{
    unsigned int Size;
    VertexFormat* Formats;
};

class Material;
class Camera;
class GameObject;

class Mesh
{
protected:
    GLuint m_VBO;
    GLuint m_IBO;

    unsigned int m_NumVerts;
    unsigned int m_NumIndices;

    GLenum m_PrimitiveType;

public:
    Mesh();
    ~Mesh();

    void Init(VertexFormat* pVerts, int numVerts, unsigned int* pIndices, int numIndices, GLenum primitiveType, GLenum usage);
    void Init(VertexFormat* pVerts, unsigned int numVerts, GLenum primitiveType);
    void Init(MeshInitData* data);
    void Draw(Camera* pCamera, GameObject* pDrawObject, Material* pMaterial);

    void SetUniformMatrix(GLuint program, const char* name, const mat4& matrix);

    void SetUniform1f(GLuint program, const char* name, const float& num);

    void CreateBox(vec2 size, vec2 offset);

	void CreateCube(vec3 size);

	void CreateYPlane(vec2 size, ivec2 vertcount, vec2 offset = vec2(0,0)); //Create a plane on the Y axis

    void CreateZPlane(vec2 size, ivec2 vertcount, vec2 offset = vec2(0, 0)); //Create plane on the Z

    void LoadObjectFromFile(const char* filename);

    MeshInitData* ReturnObjectInformation(const char* filename);

};


