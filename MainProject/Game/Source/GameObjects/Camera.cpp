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
    m_ProjectionMatrix.CreateScale(projectionScale);
    m_ViewMatrix.CreateTranslation(position);
}
    
Camera::~Camera()
{

}
