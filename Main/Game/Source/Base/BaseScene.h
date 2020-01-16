#pragma once
#include <vector>

class GameObject;
class Game;

class BaseScene
{
public:
    BaseScene();
    virtual ~BaseScene();

    virtual void Init(Game* game, bool active = true);
    void Draw();
    void Update(float delta);

    void ActivateScene();
    void DeactivateScene();

    void ClearObjects();

    GameObject* AddGameObject(GameObject* NewGameObject);

protected:
    class Game* m_pGame;
    std::vector<GameObject*> m_pGameObjects;

    bool bIsActive;
};

