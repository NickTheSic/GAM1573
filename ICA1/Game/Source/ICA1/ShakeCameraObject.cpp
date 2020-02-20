#include "GamePCH.h"

#include "ShakeCameraObject.h"
#include "GameObjects/Camera.h"

ShakeCameraObject::ShakeCameraObject(BaseScene* pScene, std::string name, vec3 pos, vec3 rot, vec3 scale, Mesh* pMesh, fw::ShaderProgram* pShader, fw::Texture* pTexture)
: Camera( pScene, pos )
{
    m_Offset = vec3(0);
}

ShakeCameraObject::~ShakeCameraObject()
{
}

void ShakeCameraObject::Shake()
{
    // TODO_ICA1: Make the camera shake.
    //            Make sure the camera doesn't drift. i.e. Don't change the position, add offsets to it.

    //m_Offset = vec3((rand() % 2) - 2, (rand() % 2) - 2, 1);
    m_Offset = vec3(0, 0, 1);
    //m_Offset /= 10;

}

void ShakeCameraObject::Update(float deltaTime)
{
    Camera::Update( deltaTime );

    if (m_Offset.x < 0)
        m_Offset.x += deltaTime * 22;
    if (m_Offset.x > 0)
        m_Offset.x -= deltaTime * 22;

    if (m_Offset.y < 0)
        m_Offset.y += deltaTime * 22;
    if (m_Offset.y > 0)
        m_Offset.y -= deltaTime * 22;

    if (m_Offset.z > 0)
        m_Offset.z -= deltaTime * 22;

    // Set up view matrix.
    m_ViewMat.CreateSRT( vec3(1), vec3(0), m_Position + m_Offset);
    m_ViewMat.Inverse();
}
