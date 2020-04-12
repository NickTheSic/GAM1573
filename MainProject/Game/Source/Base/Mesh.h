#pragma once

#include "VertexFormat.h"

class Material;
class Camera;
class GameObject;
class drawtransform;
struct Light;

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
    virtual void Draw(Camera* pCamera, drawtransform* pDrawObject, Material* pMaterial, Light* light = nullptr); //A void pointer since I changed some data.  Wanted to follow along with the teacher

    inline void SetUniformMatrix(GLuint program, const char* name, const mat4& matrix);

    inline void SetUniform1f(GLuint program, const char* name, const float& num);

    void CreateBox(vec2 size, vec2 offset);
    void CreateCircle(float radius, float divisions, ColorByte col = ColorByte(255,255,255,255));

	void CreateCube(vec3 size);

	void CreateYPlane(vec2 size, ivec2 vertcount, vec2 offset = vec2(0,0)); //Create a plane on the Y axis

    void CreateZPlane(vec2 size, ivec2 vertcount, vec2 offset = vec2(0, 0)); //Create plane on the Z

    void LoadObjectFromFile(const char* filename);

};


