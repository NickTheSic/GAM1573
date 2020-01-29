#pragma once
#include "BaseScene.h"
class CubeScene :
    public BaseScene
{
public:
	CubeScene();
	~CubeScene();

	void Init(Game* game, ResourceManager* pResourceManager, bool active = true);

	void OnEvent(fw::Event* pEvent) override;

	void ActivateScene() override;

    void Update(float delta) override;

private:
	class GameObject* m_pCube;

	float xAngle, yAngle, zAngle, Rot;
};

