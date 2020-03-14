#pragma once
#include "../GameObjects/Player.h"
class SortingPlayer :
	public Player
{
public:
	SortingPlayer(BaseScene* pScene, Mesh* pMesh, Material* pMaterial, vec3 position, int playerNum, PlayerController* pController);
	~SortingPlayer();

	void Update(float delta) override;

protected:
	GameObject* WeldedObject = nullptr;
};

