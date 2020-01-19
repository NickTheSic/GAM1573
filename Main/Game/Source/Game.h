#ifndef __Game_H__
#define __Game_H__

class Ball;
class Camera;
class GameObject;
class ImGuiManager;
class Mesh;
class Player;
class PlayerController;
class ResourceManager;
class PhysicsScene;

class Game : public fw::GameCore
{
protected:
    ImGuiManager* m_pImGuiManager;

   // Player* m_pPlayer;
   // Camera* m_pCamera;
   //
   // GameObject* Ground;

    PhysicsScene* m_pPhysicsScene;

    //PlayerController* m_pController;

    ResourceManager* m_ResourceManager;

    IPhysicsWorld* m_pPhysicsWorld;

public:
    Game(fw::Framework* pFramework);
    virtual ~Game();

    virtual void Init() override;
    virtual void OnEvent(fw::Event* pEvent) override;
    virtual void Update(float deltaTime) override;
    virtual void Draw() override;


	Mesh* CreateNewBoxMesh(const char* name, const vec2& size, const vec2& offset = vec2(0, 0));

    IPhysicsWorld* GetPhysicsWorld() { return m_pPhysicsWorld; }

};

#endif //__Game_H__
