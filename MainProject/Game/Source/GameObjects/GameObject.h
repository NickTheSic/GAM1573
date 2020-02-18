#ifndef __GameObject_H__
#define __GameObject_H__

class Mesh;
class BaseScene;
class Camera;
class Material;

template <class t> class ObjectPool;

class GameObject
{
protected:
    BaseScene* m_pScene;
    Mesh* m_pMesh;
	Material* m_pMaterial;
    fw::IPhysicsBody* m_pPhysicsBody;
    ObjectPool<GameObject*>* m_OwningPool = nullptr;

    vec3 m_Position;

    mat4 m_ObjectMatrix;

	std::string Name;

    bool bIsActive;

public:
    GameObject(BaseScene* pScene, std::string name, vec3 pos, vec3 rot, vec3 scale, Mesh* pMesh, Material* pMaterial);
    ~GameObject();

    vec3 GetPosition() { return m_Position; }
    //float GetRadius() { return m_Radius; }

    void SetPosition(vec3 pos) { m_Position = pos; }

    void SetPhysicsBody(IPhysicsBody* body){ m_pPhysicsBody = body;}
    IPhysicsBody* GetPhysicsBody() { return m_pPhysicsBody; }

    virtual void Update(float deltaTime);
    virtual void Draw(Camera* pCamera);

    virtual void OnEvent(fw::Event* pEvent);

    void SetActive(bool active) { bIsActive = active; }
    inline bool GetActive() { return bIsActive; }
    void Activate();
    void Deactivate();

	void CreatePhysicsBody(bool isDynamic);

    void ApplyForce(vec3 dir, float force, vec3 origin);

    void MakePhysicsBox(vec3 size);
    void MakePhysicsCircle() {}

    virtual bool IsColliding(GameObject* pOtherGameObject);
    virtual void OnCollision(GameObject* pOtherGameObject);

    std::string GetName() { return Name; }

    void ObjectPoolOwner(ObjectPool<GameObject*>* owningPool);

	Mesh* GetMesh() { return m_pMesh; }

    mat4* GetMatrix() { return &m_ObjectMatrix; }
};

#endif //__GameObject_H__
