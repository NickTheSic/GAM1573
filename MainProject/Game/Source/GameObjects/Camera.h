#ifndef __Camera_H__
#define __Camera_H__

#include "GameObject.h"

class BaseScene;
class fw::Event;
class CameraController;

class Camera : public GameObject
{
protected:
    mat4 m_ViewMatrix;
    mat4 m_ProjectionMatrix;

    GameObject* m_FollowObject = nullptr;
    float m_DisctanceFrom;

    vec3 m_LookAt;

    CameraController* m_pCamControl;

public:
    Camera(BaseScene* pScene, vec3 position);
    Camera(BaseScene* pScene, vec3 position, float vfovd, float aspect, float nearz = 0.01f, float farz = 100.0f);
    Camera(BaseScene* pScene, vec3 position, GameObject* follow, float distance, float vfovd, float aspect, float nearz = 0.01f, float farz = 100.0f);
    Camera(BaseScene* pScene, vec3 position, vec3 rotation, vec3 scale);
    ~Camera();

    void Update(float delta) override;

    virtual void OnEvent(fw::Event* pEvent) override;

    void SetFollowObject(GameObject* followObj);

    void SetLookAtView(vec3& view) { m_LookAt = view; }

    void SetOrthographicProjection(float left, float right, float bottom, float top, float nearz = 0.01f, float farz = 100.0f);

    inline mat4 GetViewMatrix() { return m_ViewMatrix; }
    inline mat4 GetProjectionMatrix() { return m_ProjectionMatrix; }
};

#endif //__Camera_H__
