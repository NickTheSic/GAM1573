#ifndef __GameObject_H__
#define __GameObject_H__

class Mesh;
class BaseScene;
class Camera;
class Material;

class GameObject
{
protected:
    BaseScene* m_pScene;
    Mesh* m_pMesh;
	Material* m_pMaterial;
    fw::IPhysicsBody* m_pPhysicsBody;

    vec3 m_Position;

	std::string Name;

    float m_Radius;
	float m_Angle;

    bool bIsActive;

public:
    GameObject(BaseScene* pScene, Mesh* pMesh, Material* pMaterial, vec3 position);
    ~GameObject();

    vec3 GetPosition() { return m_Position; }
    float GetRadius() { return m_Radius; }

    void SetPosition(vec3 pos) { m_Position = pos; }

    void SetPhysicsBody(IPhysicsBody* body){ m_pPhysicsBody = body;}
    IPhysicsBody* GetPhysicsBody() { return m_pPhysicsBody; }

    virtual void Update(float deltaTime);
    virtual void Draw(Camera* pCamera);

    void SetActive(bool active) { bIsActive = active; }
    inline bool GetActive() { return bIsActive; }

	void CreatePhysicsBody(bool isDynamic);

    void ApplyForce(vec3 dir, float force, vec3 origin);

	void MakeBox(vec3 size);
    void MakeCircle() {}

    virtual bool IsColliding(GameObject* pOtherGameObject);
    virtual void OnCollision(GameObject* pOtherGameObject);

    Mesh* GetMesh() { return m_pMesh; }
};

#endif //__GameObject_H__
