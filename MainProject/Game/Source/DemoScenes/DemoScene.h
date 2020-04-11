#pragma once
#include "../Scenes/BaseScene.h"

class ParticleRenderer;
class ParticleEmmiter;

class DemoScene : public BaseScene
{
public:
	DemoScene();
	~DemoScene();

	void Init(Game* game, ResourceManager* pResourceManager, bool active);

	void Update(float delta) override;
	void Draw() override;

	void ImGuiDisplay();

protected:
	ParticleRenderer* m_ParticleRenderer;
	ParticleEmmiter*  m_ParticleEmmiter;

	GameObject* DrawOnHUDTest;
};

