#pragma once
#include <vector>

class GameObject;
class Game;
class Camera;
class fw::Event;
class ResourceManager;
struct Light;

class BaseScene
{
public:
    BaseScene();
    virtual ~BaseScene();

    virtual void Init(Game* game, ResourceManager* pResourceManager, bool active = true);
    virtual void Draw();
    virtual void Update(float delta);
    virtual void Reset();

	virtual void OnEvent(fw::Event* pEvent);

    void LoadFromFile(const char* filename, Game* game, bool active = true);

    virtual void ActivateScene();
    virtual void DeactivateScene();

    void ClearObjects();

	Game* GetGame();

    GameObject* AddGameObject(GameObject* NewGameObject);
    void RemoveGameObject(GameObject* removedObject);

    bool IsInScene(GameObject* pObj);

	bool GetIsActive() { return bIsActive; }

    Camera* GetCamera() { return ActiveCamera; }

    IPhysicsWorld* GetPhysicsWorld() { return m_pPhysicsWorld; }

    void SetSceneGLFlags(flagSize newFlag) { SceneGLFlags = newFlag; }

protected:
    Game* m_pGame;
    std::vector<GameObject*> m_pGameObjects;

    fw::FBODefinition* m_FBO = nullptr;

	Camera* ActiveCamera;
    Camera* m_HUDCamera = nullptr; //Only active if we want HUD

    std::vector<Light*> m_Light;

    IPhysicsWorld* m_pPhysicsWorld = nullptr;
    void PhysicsDebugImGui();

    flagSize SceneGLFlags = 0;
    bool bIsActive;

    inline vec3 jsonVec3(cJSON* reference); //Used for getting a vec3 from an object
    inline vec3 jsonVec3(cJSON* ref, std::string itemName); //This gets the vec3 object and then returns
};

