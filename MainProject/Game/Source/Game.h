#ifndef __Game_H__
#define __Game_H__

class Ball;
class Camera;
class GameObject;
class fw::ImGuiManager;
class Mesh;
class Player;
class PlayerController;
class ResourceManager;
class PhysicsScene;

class Game : public fw::GameCore
{
protected:
    fw::ImGuiManager* m_pImGuiManager;

	class BaseScene* ActiveScene;
    PhysicsScene* m_pPhysicsScene;
	class CubeScene* m_pCubeScene;
	class WaterScene* m_WaterScene;
    std::vector<BaseScene*> m_Scenes;

	int m_nSceneNumber;

    ResourceManager* m_ResourceManager;

    IPhysicsWorld* m_pPhysicsWorld;

	bool bWireframeTesting = false;

public:
    Game(fw::Framework* pFramework);
    virtual ~Game();

    virtual void Init() override;
    virtual void OnEvent(fw::Event* pEvent) override;
    virtual void Update(float deltaTime) override;
    virtual void Draw() override;

	//void ChangeScene();

	ResourceManager* GetResourceManager() {return m_ResourceManager;}

	Mesh* CreateNewBoxMesh(const char* name, const vec2& size, const vec2& offset = vec2(0, 0));
	Mesh* CreateNewCubeMesh(const char* name, const vec3& size);
	Mesh* CreateNewPlaneMesh(const char* name, const vec2& size, const ivec2& vertcount, const vec2& offset = vec2(0,0));

    IPhysicsWorld* GetPhysicsWorld() { return m_pPhysicsWorld; }

};

#endif //__Game_H__
