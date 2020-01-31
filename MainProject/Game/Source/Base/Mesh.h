#ifndef __Mesh_H__
#define __Mesh_H__

#include "VertexFormat.h"

class Material;
class Camera;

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
    void Draw(Camera* pCamera, vec3 pos, Material* pMaterial);


    void CreateBox(vec2 size, vec2 offset);

	void CreateCube(vec3 size);

	void CreatePlane(vec2 size, ivec2 vertcount, vec2 offset = vec2(0,0), bool isDots = false);

    mat4 m_EditableWorldMat;
};

#endif //__Mesh_H__
