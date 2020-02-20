#ifndef __Game_H__
#define __Game_H__

#include <future>

class Ball;
class Camera;
class GameObject;
class fw::ImGuiManager;
class Mesh;
class Player;
class PlayerController;
class ResourceManager;
class PhysicsScene;
struct MeshInitData;

class Game : public fw::GameCore
{
protected:
    fw::ImGuiManager* m_pImGuiManager;

	class BaseScene* ActiveScene;
    PhysicsScene* m_pPhysicsScene;
	class CubeScene* m_pCubeScene;
	class WaterScene* m_WaterScene;
    std::map<std::string, BaseScene*> m_Scenes;

	int m_nSceneNumber;
	std::vector<std::string> m_SceneNames; //I don't want to completly change my code right now but also add maps

    ResourceManager* m_ResourceManager;

    flagSize MyGLFlags = 0;
    // 1 = Polygon as Line or Fill
    //2 = Cull front or back face
    //4 = Depth maybe?
	//8 = CullFaceEnabled

    void ChangeGLPolygonMode(); //Lines or Fill
    void ChangeGLCullMode(); //Which face to cull
    void ChangeGLDepthTest(); //Depth test on or off
	void ChangeCullEnabled(); //If we cull faces

    void ImGuiDisplayInformation();

    void LoadObjectLoadedScene(const char* filename, const char* levelName, vec3 scale = vec3(1,1,1));
    void LoadJsonLoadedScene(const char* filename, const char* scenename, flagSize sceneFlags);

    std::vector<std::future<void>> m_Futures;
    std::vector<std::future<MeshInitData*>> m_LoadedFutureMeshes;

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

    void SetGLFlags(flagSize& newFlags); //Lets anything change flags since I now want the number to change based on how the scene changes stuff
};

#endif //__Game_H__
