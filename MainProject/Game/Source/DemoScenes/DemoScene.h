#pragma once
#include "../Scenes/BaseScene.h"

class DemoScene : public BaseScene
{
public:
	DemoScene();
	~DemoScene();

	void Init(Game* game, ResourceManager* pResourceManager, bool active);

	void Update(float delta) override;

	void ImGuiDisplay();

protected:

};

