#ifndef __GameObject_H__
#define __GameObject_H__

class Mesh;
class Game;
class Camera;

class GameObject
{
protected:
    Game* m_pGame;
    Mesh* m_pMesh;
    fw::ShaderProgram* m_pShader;
    fw::Texture* m_pTexture;
    fw::IPhysicsBody* m_pPhysicsBody;

    vec3 m_Position;

    float m_Radius;

    bool bIsActive;

public:
    GameObject(Game* pGame, Mesh* pMesh, fw::ShaderProgram* pShader, fw::Texture* pTexture, vec3 position);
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

    void MakeBox() {}
    void MakeCircle() {}

    virtual bool IsColliding(GameObject* pOtherGameObject);
    virtual void OnCollision(GameObject* pOtherGameObject);
};

#endif //__GameObject_H__
