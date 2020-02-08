#pragma once
#include "BaseScene.h"

class WaterScene :
	public BaseScene
{
public:
	WaterScene();
	~WaterScene();

	virtual void Init(Game* game, ResourceManager* pResourceManager, bool active = true);
	virtual void Update(float delta);
	virtual void OnEvent(fw::Event* pEvent);

	virtual void Draw() override;

	virtual void ActivateScene();
	virtual void DeactivateScene();

	void DrawImGui();

private:
	class GameObject* m_pPlane;

	float angle;
};

