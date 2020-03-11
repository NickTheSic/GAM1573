#include "GamePCH.h"
#include "TrigPickup.h"

TrigPickup::TrigPickup(BaseScene* pScene, std::string name, vec3 pos, vec3 rot, vec3 scale, Mesh* pMesh, fw::ShaderProgram* pShader, fw::Texture* pTexture)
: GameObject( pScene, name, pos, rot, scale, pMesh, pShader, pTexture )
{
}

TrigPickup::~TrigPickup()
{
}

void TrigPickup::Update(float deltaTime)
{
    GameObject::Update( deltaTime );

    vec3 Rot = GetRotation();
    Rot.x += 30 * deltaTime;
    Rot.y += 10 * deltaTime;
    SetRotation(Rot);

    if (m_pOrbitObject == nullptr)
        return;

    vec3 origin = m_pOrbitObject->GetPosition();

    vec3 dir = m_Position - origin;
    dir.Normalize();

    //float orbitAngle = atan2f(dir.z, dir.x);
    orbitAngle += deltaTime;

    vec3 nPos(cos(orbitAngle) + origin.x, GetPosition().y + origin.y, sin(orbitAngle) + origin.z);

    SetPosition(nPos);
}

void TrigPickup::OrbitObject(GameObject* Follow)
{
    if (m_pOrbitObject != nullptr)
        return;

    if (Follow != this)
        m_pOrbitObject = Follow;

    vec3 origin = m_pOrbitObject->GetPosition();
    
    vec3 dir = m_Position - origin;
    vec3 dir2 = dir.GetNormalized();
    
    orbitAngle = atan2f(dir2.z + dir.z,dir2.x +  dir.x);
};

