#ifndef __Player_H__
#define __Player_H__

#include "GameObject.h"

class Mesh;
class PlayerController;
class BaseScene;
class Material;

class Player : public GameObject
{
protected:
    PlayerController* m_pController;
    int m_PlayerNumber;

public:
    Player(BaseScene* pScene, Mesh* pMesh, Material* pMaterial, vec3 position, int playerNum, PlayerController* pController);
    virtual ~Player();

    virtual void Update(float deltaTime);

    void Reset();
};

#endif //__Player_H__
