#include "GamePCH.h"

#include "Base/Mesh.h"
#include "GameObjects/GameObject.h"
#include "GameObjects/Camera.h"
#include "Game.h"
#include "Scenes/BaseScene.h"

using namespace fw;

Camera::Camera(BaseScene* pScene, vec3 position)
: GameObject( pScene, "Camera", position, vec3(0,0,0), vec3(1,1,1), nullptr, nullptr)
, m_FollowObject(nullptr)
{
    m_LookAt = vec3(0,0,0);
    //m_ProjectionMatrix.CreatePerspectiveHFoV(projectionScale.y, projectionScale.x, 0.01f, 100.f);
    m_ProjectionMatrix.CreatePerspectiveVFoV(80.0, 1.0f, 0.01f, 100.f);
    m_ViewMatrix.CreateLookAtView(position, Vector3(0,1,0), Vector3(0,0,0));
}

Camera::Camera(BaseScene* pScene, vec3 position, float vfovd, float aspect, float nearz, float farz)
    : GameObject (pScene, "Camera", position, vec3(0, 0, 0), vec3(1, 1, 1), nullptr, nullptr)
    , m_FollowObject(nullptr)
{
    m_LookAt = vec3(0, 0, 0);
    m_ProjectionMatrix.CreatePerspectiveVFoV(vfovd, aspect, nearz, farz);
    m_ViewMatrix.CreateLookAtView(position, Vector3(0, 1, 0), Vector3(0, 0, 0));
}

Camera::Camera(BaseScene* pScene, vec3 position, GameObject* follow, float distance, float vfovd, float aspect, float nearz, float farz)
    :GameObject(pScene, "Camera", position, vec3(0, 0, 0), vec3(1, 1, 1), nullptr, nullptr)
    , m_FollowObject(nullptr)
{
    m_LookAt = vec3(0,0,0);
    m_ProjectionMatrix.CreatePerspectiveVFoV(vfovd, aspect, nearz, farz);
    m_ViewMatrix.CreateLookAtView(position, Vector3(0, 1, 0), Vector3(0, 0, 0));
    m_FollowObject = follow;
    m_DisctanceFrom = distance;
}

Camera::Camera(BaseScene* pScene, vec3 position, vec3 rotation, vec3 scale) :
    GameObject(pScene, "Camera_Main", position, rotation, scale, nullptr, nullptr)
{
    fw::OutputMessage("The Camera from jSON is being used");
    m_LookAt = vec3(0);
    m_ViewMatrix.CreateSRT(scale, rotation, position);
    m_ProjectionMatrix.CreatePerspectiveVFoV(80.0, 1.0f, 0.01f, 100.f);
}
    
Camera::~Camera()
{

}

void Camera::Update(float delta)
{
    ImGui::Begin("Camera Debug");
    ImGui::DragFloat3("Camera Position", &m_Position[0], 0.25f);
    ImGui::DragFloat3("Camera Look at", &m_LookAt[0], 0.25f);
    ImGui::End();

    m_ViewMatrix.CreateLookAtView(m_Position, Vector3(0, 1, 0), m_LookAt);
}

void Camera::OnEvent(fw::Event* pEvent)
{
    if (pEvent->GetType() == "InputEvent")
    {
        InputEvent* pIE = (InputEvent*)pEvent;
        if (pIE->GetState() == InputState::MouseWheel && pIE->GetDevice() == InputDevice::Mouse)
        {
            float i = pIE->GetMouseWheel();
            Clamp(i, -1, 1);
            m_Position.z += i;
        }
    }
}

void Camera::SetFollowObject(GameObject* followObj)
{
    if (followObj != nullptr)
        m_FollowObject = followObj;
}

void Camera::SetOrthographicProjection(float left, float right, float bottom, float top, float nearz, float farz)
{
    m_ProjectionMatrix.CreateOrtho(left, right, bottom, top, nearz, farz);
}
