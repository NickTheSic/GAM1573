#pragma once

#include "BaseScene.h"
#include "Base/ObjectPool.h"

class BoxStacking :  public BaseScene
{
public:
    BoxStacking();
    ~BoxStacking();

    void Init(Game* game, ResourceManager* pResourceManager, bool active = true) override;

    void Update(float delta) override;

    void ActivateScene() override;
    void DeactivateScene() override;

protected:

    ObjectPool<GameObject*> m_PhysicsBoxPool;

};

