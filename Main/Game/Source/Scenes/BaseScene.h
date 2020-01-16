#pragma once
#include <vector>

class GameObject;
class Game;
class ResourceManager;

class BaseScene
{
public:
    BaseScene();
    virtual ~BaseScene();

    virtual void Init(Game* game, ResourceManager* pResourceManager, bool active = true);
    void Draw();
    void Update(float delta);

    void ActivateScene();
    void DeactivateScene();

    void ClearObjects();

	Game* GetGame();

    GameObject* AddGameObject(GameObject* NewGameObject);

protected:
    Game* m_pGame;
    std::vector<GameObject*> m_pGameObjects;

    bool bIsActive;
};

