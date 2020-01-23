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

private:
	class GameObject* m_pCube;
};

