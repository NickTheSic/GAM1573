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

public:
    Camera(BaseScene* pScene, vec3 position, vec2 projectionScale);
    ~Camera();

    vec2 GetProjectionScale() { return m_ProjectionScale; }
    inline mat4 GetViewMatrix() { return m_ViewMatrix; }
    inline mat4 GetProjectionMatrix() { return m_ProjectionMatrix; }
};

#endif //__Camera_H__
