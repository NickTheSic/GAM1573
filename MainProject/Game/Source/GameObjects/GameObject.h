#ifndef __GameObject_H__
#define __GameObject_H__
#include "Base/drawtransform.h"

class Mesh;
class BaseScene;
class Camera;
class Material;

template <class t> class ObjectPool;
class GameObjectPool;
struct Light;

class TweenObject;

class GameObject : public drawtransform
{
protected:
    BaseScene* m_pScene;
    Mesh* m_pMesh;
	Material* m_pMaterial;
    fw::IPhysicsBody* m_pPhysicsBody;
    ObjectPool<GameObject*>* m_OwningPool = nullptr;

    vec3 m_Position;
    vec3 m_Rotation;
    vec3 m_Scale;

    vec3 m_InitialPosition;
    vec3 m_InitialRotation;
    vec3 m_InitialScale;

    GameObject* m_Parent = nullptr;

    mat4 m_ObjectMatrix;

	std::string Name;

    bool bIsActive;

public:
    GameObject(BaseScene* pScene, std::string name, vec3 pos, vec3 rot, vec3 scale, Mesh* pMesh, Material* pMaterial);
    virtual ~GameObject();

    vec3 GetPosition() { return m_Position; }
    vec3* GetPositionPointer() { return &m_Position; }
    vec3 GetRotation() { return m_Rotation; }
    vec3 GetScale() { return m_Scale; }

    virtual mat4 GetMartix();
    //float GetRadius() { return m_Radius; }

    void SetPosition(vec3 pos) { m_Position = pos; m_ObjectMatrix.CreateTranslation(pos); }
    void SetRotation(vec3 rot) { m_Rotation = rot; }
    void SetScale(vec3 scale) { m_Scale = scale; }

    void SetMaterial(Material* mat);// { m_pMaterial = mat; }

    void SetPhysicsBody(IPhysicsBody* body){ m_pPhysicsBody = body;}
    IPhysicsBody* GetPhysicsBody() { return m_pPhysicsBody; }

    virtual void Update(float deltaTime);
    virtual void Draw(Camera* pCamera, std::vector<Light*> pLight);

    virtual void OnEvent(fw::Event* pEvent);

    void SetActive(bool active) { bIsActive = active; }
    inline bool GetActive() { return bIsActive; }
    void Activate();
    void Deactivate();

    virtual void OnHitFunction(GameObject* objA, GameObject* objB);
    virtual void OnCollisionEnd(GameObject* objA, GameObject* objB);

    virtual void Reset();

	void CreatePhysicsBody(bool isDynamic);
    void CreateKinematicPhysicsBody();

    void ApplyForce(vec3 dir, float force, vec3 origin);

    void MakePhysicsBox(vec3 size);
    void MakePhysicsCircle() {}

    virtual bool IsColliding(GameObject* pOtherGameObject);
    virtual void OnCollision(GameObject* pOtherGameObject);

    std::string GetName() { return Name; }

    void ObjectPoolOwner(ObjectPool<GameObject*>* owningPool);

	Mesh* GetMesh() { return m_pMesh; }

    mat4 GetMatrix() { 
        TODO("Fix");
        if (m_Parent!= nullptr)
        {
            //TODO Verify this works properly
          return (m_ObjectMatrix * (m_Parent->GetMatrix()));
        }
        return m_ObjectMatrix; 
    }

    void SetParent(GameObject* parent) { m_Parent = parent; }
    void UnsetParent() { m_Parent = nullptr; }

    TweenObject* m_TweenObj = nullptr; TODO("Making public since lazy");

    static GameObject* StaticClass()
    {
        //I feel like I used this in unreal and I want to do something with this for some reason
        return &GameObject(nullptr, "", 0, 0, 0, nullptr, nullptr);
    }

};

#endif //__GameObject_H__
