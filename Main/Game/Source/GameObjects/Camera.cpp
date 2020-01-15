#include "GamePCH.h"

#include "Base/Mesh.h"
#include "GameObjects/GameObject.h"
#include "GameObjects/Camera.h"
#include "Game.h"
#include "Base/BaseScene.h"

using namespace fw;

Camera::Camera(Scene* pScene, vec2 position, vec2 projectionScale)
: GameObject( pScene, nullptr, nullptr, 0, position )
, m_ProjectionScale( projectionScale )
{
}
    
Camera::~Camera()
{
}
