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
    void Draw() override;

    void ActivateScene() override;
    void DeactivateScene() override;

    void PlaceBox();

    void ImGuiDisplay();

protected:

    float m_TestActivateTimer;

    ObjectPool<GameObject*> m_PhysicsBoxPool;

};

