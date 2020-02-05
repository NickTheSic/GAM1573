#ifndef __Camera_H__
#define __Camera_H__

#include "GameObject.h"

class BaseScene;

class Camera : public GameObject
{
protected:
    vec2 m_ProjectionScale;
    mat4 m_ViewMatrix;
    mat4 m_ProjectionMatrix;

    GameObject* m_FollowObject = nullptr;
    float m_DisctanceFrom;

    vec3 m_LookAt;

public:
    Camera(BaseScene* pScene, vec3 position, vec2 projectionScale);
    Camera(BaseScene* pScene, vec3 position, float vfovd, float aspect, float nearz = 0.01f, float farz = 100.0f);
    Camera(BaseScene* pScene, vec3 position, GameObject* follow, float distance, float vfovd, float aspect, float nearz = 0.01f, float farz = 100.0f);
    ~Camera();

    void Update(float delta) override;

    void SetFollowObject(GameObject* followObj);

    vec2 GetProjectionScale() { return m_ProjectionScale; }
    inline mat4 GetViewMatrix() { return m_ViewMatrix; }
    inline mat4 GetProjectionMatrix() { return m_ProjectionMatrix; }
};

#endif //__Camera_H__
