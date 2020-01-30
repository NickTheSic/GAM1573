#include "GamePCH.h"

#include "Base/Mesh.h"
#include "GameObjects/GameObject.h"
#include "GameObjects/Camera.h"
#include "Game.h"
#include "Scenes/BaseScene.h"

using namespace fw;

Camera::Camera(BaseScene* pScene, vec3 position, vec2 projectionScale)
: GameObject( pScene, nullptr, nullptr, position )
, m_ProjectionScale( projectionScale )
{
    m_ProjectionMatrix.CreatePerspectiveVFoV(80.0, 1.0f, 0.01f, 100.f);
    m_ViewMatrix.CreateLookAtView(position, Vector3(0,1,0), Vector3(0,0,0));
}
    
Camera::~Camera()
{

}
