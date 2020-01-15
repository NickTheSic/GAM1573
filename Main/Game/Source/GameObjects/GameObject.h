#ifndef __GameObject_H__
#define __GameObject_H__

class Mesh;
class Scene;

class GameObject
{
protected:
    Scene* m_pScene;
    Mesh* m_pMesh;
    fw::ShaderProgram* m_pShader;
    fw::Texture* m_pTexture;

    vec2 m_Position;

    float m_Radius;

    bool bIsActive;

public:
    GameObject(Scene* pGame, Mesh* pMesh, fw::ShaderProgram* pShader, fw::Texture* pTexture, vec2 position);
    ~GameObject();

    vec2 GetPosition() { return m_Position; }
    float GetRadius() { return m_Radius; }

    void SetPosition(vec2 pos) { m_Position = pos; }

    virtual void Update(float deltaTime);
    virtual void Draw(Camera* pCamera);

    void SetActive(bool active) { bIsActive = active; }
    inline bool GetActive() { return bIsActive; }

    virtual bool IsColliding(GameObject* pOtherGameObject);
    virtual void OnCollision(GameObject* pOtherGameObject);
};

#endif //__GameObject_H__
